/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/
// COSTRUTTORE
//costruttore è la definizione dei parametri della classe

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================

// LISTA DELLE INIZIALIZZAZIONI
MorphologyAudioProcessor::MorphologyAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ), mAPVTS(*this, nullptr, "PARAMETERS", createParameters())  // Parametri: (AudioProcessor &processorToConnectTo, parola chiave utilizzata this*, fa riferimento con puntatore con l'AudioProcessor in uso, cioè il MorphologyAudioProcessor - UndoManager *undoManagerToUse, per questo parametro non è necessario impostare nulla ovvero parola chiave nullptr - const Identifier &valueTreeType è una stringa che fa riferimento al bisogno di questo in punti di riferimento successivi a uesto particolare ValueTree, viene definita arbitrariamente "PARAMETERS" -  ParameterLayout parameterLayout è un oggetto della classe ParameterLayout che contiene una serie di parametri audio che sono in utilizzo dal plugin, la funzione di richiamo è createParameters())


#endif

// COSTRUTTORE
{
    mFormatManager.registerBasicFormats(); // metodo agevole per facilitare il registro dei formati che vengono con Juce
    mAPVTS.state.addListener(this); // state è attributo pubblico di ValueTree sullo stato dell'intero processo
    // ValueTree fa parte della classe AudioProcessorValueTreeState e serve per la gestione dello stato dell'intero AudioProcessor
    // addListener permette di ascoltare ciò che avviene nel ValueTree all'interno di questo Processor
    
    for (int i =0; i < mNumVoices; i++)
    {
        mSampler.addVoice (new juce::SamplerVoice()); // Classe SamplerVoice, numero di voci eseguibili dal campionatore
    }
}

// DECOSTRUTTORE
MorphologyAudioProcessor::~MorphologyAudioProcessor() // tilde indica decostruttore
{
    mFormatReader = nullptr;
    
}

//==============================================================================
const juce::String MorphologyAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MorphologyAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MorphologyAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MorphologyAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}


double MorphologyAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MorphologyAudioProcessor::getNumPrograms()
{
    return 1;   // alcuni host non rispondono correttamente se viene dichiarato che non ci sono programmi,
                // dichiarare 1, anche se non si stanno effettivamente implementando programmi.
}

int MorphologyAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MorphologyAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String MorphologyAudioProcessor::getProgramName (int index)
{
    return {};
}

void MorphologyAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void MorphologyAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Utilizzare questo metodo per eseguire eventuali operazioni preliminari alla riproduzione.
    // per evitare che il plugin si interrompa va impostato il samplerate preventivamente
    
    mSampler.setCurrentPlaybackSampleRate(sampleRate); //setCurrentPlaybackSampleRate comunica al sintetizzatore quale frequenza di campionamento è stata utilizzata per il render. Questo valore è indirizzato alle voci così che possano eseguire all'altezza (pitch) corretta. // sampleRate è la frequenza di campionamento
    // sampleRate è la frequenza di campionamento che verrà utilizzata dal mSampler
    
    updateADSR();
}

void MorphologyAudioProcessor::releaseResources()
{
    // Quando la riproduzione si interrompe, si può sfruttare questa opportunità per liberare qualsiasi memoria allocata
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MorphologyAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // Verifica se il layout è supportato.
    // In questo codice modello supportiamo solo configurazioni mono o stereo.
    // Alcuni host di plugin, come certe versioni di GarageBand, caricano
    // solo plugin che supportano layout di bus stereo.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // Controlla se il layout di input corrisponde al layout di output.
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void MorphologyAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    //updateADSR(); // inoltra i dati dal PluginEditor sul PluginProcessor

    // Nel caso in cui vi siano più canali di uscita che di ingresso, questo codice azzera
    // i canali di uscita che non contengono dati di ingresso poiché non è
    // garantito che siano vuoti: potrebbero contenere dati residui.
    // Questa precauzione serve a evitare fastidiosi feedback acustici alla prima compilazione del plugin
    // Non è necessario usare questo codice se l'algoritmo sovrascrive sempre tutti i canali di uscita.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());
    
    if (mShouldUpdate)
    {
        updateADSR();
    }

    // Qui è dove normalmente si implementa il cuore dell'elaborazione audio del plugin.
    // Ripristinare lo stato se il ciclo interno elabora i campioni mentre quello esterno gestisce i canali.
    // In alternativa, si possono elaborare i campioni con i canali interlacciati mantenendo lo stesso stato.
    
    updateADSR();

    mSampler.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples()); // Crea il blocco successivo dell'uscita audio. Questo elaborerà i successivi numSamples di dati da tutte le voci e aggiungerà quell'output al blocco audio fornito, a partire dall'offset specificato. Da considerare che i dati verranno aggiunti al contenuto corrente del buffer, quindi andrebbero cancellati prima di richiamare questo metodo, se necessario. Gli eventi midi nel buffer inputMidi vengono analizzati per gli eventi di note e controller e questi vengono utilizzati per attivare le voci. Si noti che l'offset startSample si applica sia al buffer di uscita audio che al buffer di ingresso midi, quindi tutti gli eventi midi con timestamp al di fuori della regione specificata verranno ignorati. costruttore: (AudioBuffer< float > & outputAudio, const MidiBuffer & inputMidi, int startSample, int numSamples)
        // buffer è il buffer di destinazione da riempire con dati audio
        // crea un buffer midi contenente un singolo messaggio midi
        // startSample è il primo campione del buffer dal quale la callback si aspetta di scrivere dati
        // numSamples è il numero di campioni nel buffer dei quali la callback si aspetta di riempirsi
        // restituisce il numero di campioni allocati in ognuno dei canali buffer
    
}

//==============================================================================
bool MorphologyAudioProcessor::hasEditor() const
{
    return true; // (impostare su false per non fornire un editor)
}

juce::AudioProcessorEditor* MorphologyAudioProcessor::createEditor()
{
    return new MorphologyAudioProcessorEditor (*this);
}

//==============================================================================
void MorphologyAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // È opportuno utilizzare questo metodo per memorizzare i parametri nel blocco di memoria.
    // È possibile farlo salvando dati grezzi oppure utilizzando le classi XML o ValueTree
    // come intermediari, per facilitare il salvataggio e il caricamento di dati complessi.
    
    auto state = mAPVTS.copyState();
    state.setProperty ("lastOpenedFile", file.getFullPathName(), nullptr);
    
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MorphologyAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // È opportuno utilizzare questo metodo per ripristinare i parametri da questo blocco di memoria,
    // il cui contenuto sarà stato generato dalla chiamata a getStateInformation().
    
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (mAPVTS.state.getType()))
            mAPVTS.replaceState (juce::ValueTree::fromXml (*xmlState));
    
    if (mAPVTS.state.hasProperty ("lastOpenedFile"))
    {
        juce::File lastOpened { mAPVTS.state.getProperty ("lastOpenedFile") };
        
        if (lastOpened.existsAsFile())
        {
            auto reader = mFormatManager.createReaderFor (lastOpened);
            
            juce::BigInteger range;
            range.setRange (0, 128, true);
            
            mSampler.addSound (new juce::SamplerSound ("Sampler", *reader, range, 60, 0.1, 0.1, 10.0));
            
            updateADSR();
        }
    }
    //mShouldUpdate = true;
}

void MorphologyAudioProcessor::loadFile() // creo funzione caricamento file
// quando carichiamo un file audio creiamo un campione sonoro (sample sound)
// SamplerSound è classe che deriva da classe SynthesiserSound
{
    juce::FileChooser chooser {"Select a file"}; // classe FileChoser + definizione parametri del suo costruttore (char)
    if (chooser.browseForFileToOpen()) // browseForFileToOpen mostra una finestra di dialogo per scegliere il file da aprire
        {
            // auto file =
            file = chooser.getResult(); // getResult restituisce l'ultimo file scelto dal metodo di browser
            // PREVEDERE CARICAMENTO AUTOMATICO
            mFormatReader = mFormatManager.createReaderFor(file); // createReaderFor ricerca attraverso i formati conosciuti per tentare di creare un lettore adatto per questo stream
        }
    
    juce::BigInteger range; // BigInteger crea oggetto per il range midi della tastiera
    range.setRange(0, 128, true); // setRange imposta range per tastiera midi, 0 valore di inizio, 128 il numero di note
    
    mSampler.addSound(new juce::SamplerSound("Sampler", *mFormatReader, range, 60, 0.1, 0.1, 10.0)); // addSound è metodo della classe SynthesiserSound e aggiunge un nuovo suono al sintetizzatore //SamplerSound è una sottoclasse di SynthesiserSound che rappresenta un campionamento audio //SamplerSound: elementi costruttore: const String &name, AudioFormatReader &source, const BigInteger &midiNotes, int midiNoteForNormalPitch, double attackTimeSecs, double releaseTimeSecs, double maxSampleLengthSeconds//  //*mFormatReader con l'operatore stella (asterisco) è riferimento a FormatReader
    
    updateADSR();
}

void MorphologyAudioProcessor::updateADSR()
{
 
    // VALUE TREE SI CONNETTE A ADSR E FA UPDATE PARAMETRI ADSR
    mADSRParams.attack = mAPVTS.getRawParameterValue("ATTACK")->load();
    //getRawParameterValue è una funzione che restituisce un puntatore float std atomic
    // load() è un metodo della classe std atomic, i tipi atomic fanno parte della libreria standard c++ e restituisce il valore di attacco attuale
    // I tipi atomic sono tipi che incapsulano un valore il cui accesso è garantito per non causare gare di dati e possono essere utilizzati per sincronizzare gli accessi alla memoria tra diversi thread.
    
    mADSRParams.decay = mAPVTS.getRawParameterValue("DECAY")->load();
    mADSRParams.sustain = mAPVTS.getRawParameterValue("SUSTAIN")->load();
    mADSRParams.release = mAPVTS.getRawParameterValue("RELEASE")->load();
    
    //DBG("Attack: " << attack << "Decay: " << decay << "Sustain: " << sustain << "Release: " << release); // DBG è debug
    for (int i = 0; i < mSampler.getNumSounds(); i++) // getNumSounds è metodo della classe Synthesiser che restituisce il numero di suoni aggiunti al synth
        // SamplerSound è classe che deriva da classe SynthesiserSound
        // accertarsi che si tratti della classe SamplerSound permette di stabilire quali metodi della classe possono essere utilizzati
        
    {
        if (auto sound = dynamic_cast<juce::SamplerSound*>(mSampler.getSound(i).get() )) // sound è variabile, dynamic cast prende il getto sonoro dal sintetizzatore e viene formato "castato" come sampler sounds
            // per garantire che il suono provenga dal SamplerSound, va utilizzato il dynamic casting
            // Dynamyc_cast prende il suono mSampler con il metodo getSound e verifica se è un SamplerSound
            // metodo get() permette di eseguire il puntatore su se stesso
            // metodo .getSound(i) della classe Synthesiser che restituisce il suono specificato
        {
            sound->setEnvelopeParameters(mADSRParams);
            // Argomento: ADSR::Parameters parametersToUse è oggetto inviluppo creato nell'header
            
        }
        
    }

}

juce::AudioProcessorValueTreeState::ParameterLayout MorphologyAudioProcessor::createParameters() // crea una funzione che alla fine restituisce un ParameterLayout dell'AudioProcessorValueTreeState
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> parameters;
    // std è la standard library di c++
    // vector è un contenitore di sequenze che incapsula array di dimensioni dinamiche
    // unique_ptr è un puntatore intelligente che possiede e gestisce un altro oggetto tramite un puntatore e dispone di quell'oggetto quando unique_ptr esce dall'ambito
    // creo un vettore di tipo puntatori di tipo univoci
    // RangedAudioParameter è una classe basilare astratta utilizzata da alcune classi AudioProcessorParameter aiutanti
    // i parametri sono: AudioParameterBool di tipo boolean (on/off), AudioParameterChoice ovvero di scelta tra un paio di opzioni, AudioParameterFloat ovvero una sottoclasse dell'AudioProcessorParameter che fornisce un modo semplice di creare un parametro il quale sia mappato sotto un NormalisableRange fornito. Quindi, un valore numerico con decimali (utilizzabile per l'inviluppo ADSR), AudioParameterInt per valori integer cioè interi.
    //AudioProcessorParameter è unca classe basilare astratta per parametri di oggetti che possono essere aggiunti a un AudioProcessor.
    
    // CONNETTE SLIDER A VALUE TREE
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("ATTACK", "Attack", 0.0f, 5.0f, 0.0f));
    // push_back respinge un nuovo range dell'AudioParameter
    // necessità di allocare memoria
    // make_unique permette l'allocazione di memoria per un unico puntatore
    // AudioParameterFloat è il tipo di parametro per l'attack, decay, sustain, release
    // Parametri dell'AudioParameterFloat: (String parameterID, String parameterName, float minValue, float maxValue, float defaultValue) - Il parameterID deve essere un identificatore univoco per questo parametro, come un nome di variabile; può contenere caratteri alfanumerici e trattini bassi, ma non spazi. - Il parameterName è il nome del parametro che verrà visualizzato sullo schermo.
    
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("DECAY", "Decay", 0.0f, 3.0f, 2.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("SUSTAIN", "Sustain", 0.0f, 1.0f, 1.0f));
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>("RELEASE", "Release", 0.0f, 5.0f, 2.0f));
    
    
    // in questo modo ho creato i 4 parametri da mandare all'AudioProcessorValueTreeState
    
    
    
    return {parameters.begin(), parameters.end()}; //restituisce una lista di parametri ordinati dall'inizio alla fine
    
    //std::vector<std::unique_ptr<juce::RangedAudioParameter>> path;
    //juce::File myfile;
}

void MorphologyAudioProcessor::valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property)
// il metodo valueTreePropertyChanged è chiamato quando la proprietà di questo albero o dei sottoalberi è cambiato
// quando si registra un ascoltatore su un albero, riceverà questa callback per le modifiche alle proprietà in quell'albero e anche per qualsiasi suo figlio, (ricorsivamente, a qualsiasi profondità). 
// Se l'albero ha alberi secondari ma vanno conosciute le modifiche all'albero di primo livello, controllare semplicemente il parametro dell'albero in questo callback per assicurarsi che sia l'albero di interesse.
// Parametri: ValueTree & treeWhosePropertyHasChanged, const Identifier & property


{
    mShouldUpdate = true;
}



//==============================================================================
// Crea nuova istanza plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MorphologyAudioProcessor();
}

