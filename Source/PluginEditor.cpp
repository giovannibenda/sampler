// Il PluginEditor è il punto in cui dove possiamo disegnare tutti i controlli grafici

/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h" // importa
#include "PluginEditor.h" // importa

//==============================================================================

// COSTRUTTORE (perchè abbiamo lo stesso nome della classe in cui siamo: MorphologyAudioProcessorEditor) e viene richiamato una sola volta quando il plug in viene inizializzato
// L'editor è la finestra principale

MorphologyAudioProcessorEditor::MorphologyAudioProcessorEditor (MorphologyAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    
    auto logoImage = juce::ImageCache::getFromMemory(BinaryData::LOGO_MORPHOLOGY_png, BinaryData::LOGO_MORPHOLOGY_pngSize); // variabile
    // ImageCache è una classe globale di immagini che sono state caricate da files o memoria
    // getFromMemory è metodo della classe ImageCache e carica un'immagine dalla memoria interna, restituisce un tipo immagine
    // Parametri: imageData è il blocco di memoria contenente i dati di immagine - dataSize è la dimensione del file in bytes
    // BinaryData è una classe di dati binari
    if(! logoImage.isNull())
        // ! indica not
        // boolean logoImage.isNull() restituisce true se l'immagina non è valida
        mImageComponent.setImage(logoImage, juce::RectanglePlacement());
    // setImage è una funzione della classe ImageComponent che imposta l'immagine che dovrebbe essere mostrata
    // Parametri setImage: const Image & newImage, il nome della variabile dell'immagine da utilizzare presente nella cache, RectanglePlacement placementToUse, definisce il metodo utilizzato per posizionare oggetti di forma rettangolare con seguente elenco di parametrizzazione ( xLeft = 1, xRight = 2, xMid = 4, yTop = 8, yBottom = 16, yMid = 32, stretchToFit = 64, fillDestination = 128, onlyReduceInSize = 256, onlyIncreaseInSize = 512, doNotResize = (onlyIncreaseInSize | onlyReduceInSize), centred = 4 + 32.
    else
        jassert(! logoImage.isNull());
    // jassert pausa il programma
    // evita che il processo risulti non valido
    
    
    // Assicurarsi di impostare le dimensioni dell'editor al valore desiderato
    // prima che il costruttore abbia terminato l'esecuzione.
    mLoadButton.onClick = [&]() {audioProcessor.loadFile();}; //[&]: funzione lambda, quando clicco il button esegue la seguente azione // audioProcessor (private) in PluginEditor.h permette di accedere a tutte le parti 
                                                              // presenti nelle public (information) del processore di plug in in PluginProcessor.h // mettere punto e virgola a loadFile() perchè è dentro parantesi graffa
    
    addAndMakeVisible(mImageComponent);
    
    addAndMakeVisible(mLoadButton); // addAndMakeVisible aggiunge un componente gerarchicamente figlio (mLoadButton) e lo rende visibile nel caso in cui già non lo sia
    
    
    
    //ATTACK SLIDER
    mAttackSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    // per impostare lo stile di slider prescelto, richiamarlo richiamando il metodo dello stile // SliderStyle è il tipo di slider disponibile, un enum della classe Slider // setSliderStyle cambia il tipo di interfaccia slider
    // Slider è la classe, SliderStyle l'enum della classe, RotaryVerticalDrag è il tipo di slider.
    
    mAttackSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 40, 20);
    // crea un box di testo con il parametro impostato con lo slider
    // setTextBoxStyle cambia la posizione e le proprietà del box di testo
    // TextEntryBoxPosition è la posizione del box di testo dello slider, true isReadOnly indica che è solo in lettura, se metto false posso inserire manualmente il parametro desiderato senza agire sullo slider, textEntryBoxWidth è la larghezza dell'etichetta, textEntryBoxHeight è l'altezza del box di testo.
    
    mAttackSlider.setColour(juce::Slider::ColourIds::thumbColourId, juce::Colours::antiquewhite);
    // Registri di colori da usare per un particolare scopo
    // Parametri: int colourID è un tipo della classe Slider e serve per stabilire quale parametro trattare per il colore per vari aspetti dello slider  {backgroundColourId = 0x1001200, thumbColourId = 0x1001300, trackColourId = 0x1001310, rotarySliderFillColourId = 0x1001311,rotarySliderOutlineColourId = 0x1001312, textBoxTextColourId = 0x1001400, textBoxBackgroundColourId = 0x1001500, textBoxHighlightColourId = 0x1001600,textBoxOutlineColourId = 0x1001700, Colour newColour è impostabile il colore facendo riferimento al set di colori predefiniti e nominati (lista ampia visionabile sull'API di JUCE)
    
    //mAttackSlider.setRange(0.0f, 5.0f, 0.01f);
    // setRange imposta i limiti che lo slider può raggiungere
    // double indica i numeri a virgola mobile (vedi float), double più accurato
    // newMinimum è valore inferiore
    // newMaximum è valore superiore
    // terzo argomento è il valore di incremento/decremento
    
    //mAttackSlider.addListener(this); // aggiunge un ricevitore chiamato quando il valore dello slider cambia
    // this è la parola chiave che si riferisce a MorphologyAudioProcessorEditor e quindi all'interfaccia grafica principale del plugin
    
    addAndMakeVisible(mAttackSlider);
    //mAttackSlider è il componente figlio dell'editor
    
    mAttackLabel.setFont (10.0f); // setFont cambia il tipo di carattere da usare per scrivere il testo
    
    mAttackLabel.setText("Attack", juce::NotificationType::dontSendNotification); // setText cambia il testo dell'etichetta
    // Argomenti: const String è la stringa di testo, NotificationType serve per mandare un messaggio di cambiamento di stato a ogni etichetta in ascolto ovvero Listener (Label::Listener) se il testo viene cambiato)
    
    mAttackLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::antiquewhite);
    
    mAttackLabel.setJustificationType(juce::Justification::centredTop);
    // setJustificationType imposta lo stile di giustificazione da usare per posizionare il testo
    // Argomento: (Justification justification) ovvero crea un oggetto della classe Justification usando una combinazione di posizioni dall'elenco disponibile
    // Flags { left = 1, right = 2, horizontallyCentred = 4, top = 8, bottom = 16, verticallyCentred = 32, horizontallyJustified = 64, centred = 36, centredLeft = 33, centredRight = 34, centredTop = 12, centredBottom = 20, topLeft = 9, topRight = 10, bottomLeft = 17, bottomRight = 18}
    
    mAttackLabel.attachToComponent(&mAttackSlider, false);
    // Rende questa etichetta "aderente" a un altro componente. Ciò farà sì che l'etichetta segua un altro componente, rimanendo alla sua sinistra o sopra di esso.
    // NB: Parametri: Component owner è il componente da seguire e prende un argomento puntatore, si intende che dobbiamo dargli l'indirizzo di memoria dello slider di Attacco utilizzando l'operatore &, bool onLeft se vera cioè true, l'etichetta rimarrà alla sinistra del componente; de falsa cioè false, rimarrà sotto.
    
    mAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getAPVTS(), "ATTACK", mAttackSlider);
    // i parametri sono gli stati di controllo dell'AudioProcessorValueTreeState
    // Parametri AudioProcessorValueTreeState: AudioProcessorValueTreeState& stateToUse, const String& parameterID, Slider& slider
    
    //DECAY SLIDER
    mDecaySlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    mDecaySlider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 40, 20);
    mDecaySlider.setColour(juce::Slider::ColourIds::thumbColourId, juce::Colours::antiquewhite);
    //mDecaySlider.setRange(0.0f, 5.0f, 0.01f);
    //mDecaySlider.addListener(this);
    addAndMakeVisible(mDecaySlider);
    
    
    mDecayLabel.setFont (10.0f);
    mDecayLabel.setText("Decay", juce::NotificationType::dontSendNotification);
    mDecayLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::antiquewhite);
    mDecayLabel.setJustificationType(juce::Justification::centredTop);
    mDecayLabel.attachToComponent(&mDecaySlider, false);
    mDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getAPVTS(), "DECAY", mDecaySlider);
    
    //SUSTAIN SLIDER
    mSustainSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    mSustainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 40, 20);
    mSustainSlider.setColour(juce::Slider::ColourIds::thumbColourId, juce::Colours::antiquewhite);
    //mSustainSlider.setRange(0.0f, 1.0f, 0.01f);
    //mSustainSlider.addListener(this);
    addAndMakeVisible(mSustainSlider);
    
    mSustainLabel.setFont (10.0f);
    mSustainLabel.setText("Sustain", juce::NotificationType::dontSendNotification);
    mSustainLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::antiquewhite);
    mSustainLabel.setJustificationType(juce::Justification::centredTop);
    mSustainLabel.attachToComponent(&mSustainSlider, false);
    mSustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getAPVTS(), "SUSTAIN", mSustainSlider);
    
    //RELEASE SLIDER
    mReleaseSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
    mReleaseSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, true, 40, 20);
    mReleaseSlider.setColour(juce::Slider::ColourIds::thumbColourId, juce::Colours::antiquewhite);
    //mReleaseSlider.setRange(0.0f, 5.0f, 0.01f);
    //mReleaseSlider.addListener(this);
    addAndMakeVisible(mReleaseSlider);
    
    mReleaseLabel.setFont (10.0f);
    mReleaseLabel.setText("Release", juce::NotificationType::dontSendNotification);
    mReleaseLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::antiquewhite);
    mReleaseLabel.setJustificationType(juce::Justification::centredTop);
    mReleaseLabel.attachToComponent(&mReleaseSlider, false);
    mReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(audioProcessor.getAPVTS(), "RELEASE", mReleaseSlider);
    
    
    setSize (600, 300); // imposta la dimensione del componente in pixels
}

MorphologyAudioProcessorEditor::~MorphologyAudioProcessorEditor()
{
}

//==============================================================================
void MorphologyAudioProcessorEditor::paint (juce::Graphics& g)
{
    // Il componente è opaco, quindi va riempito completamente lo sfondo con un colore a tinta unita
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    //g.setColour (juce::Colours::white);
    //g.setFont (15.0f);
   // g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void MorphologyAudioProcessorEditor::resized() // mette a schermo gli elementi del costruttore
{
    // Punto in cui definire le posizioni di eventuali sottocomponenti nell'editor.
    const auto startX = 0.3f;
    const auto startY = 0.7f;
    // const: costante, perchè non abbiamo bisogno di modificare larghezza o altezza dello slider continuamente
    // auto: deduce il tipo di una variabile dichiarata dall'espressione di inizializzazione.
    
    const auto dialWidth = 0.1f; // larghezza slider
    const auto dialHeight = 0.25f; // altezza slider
    
    mLoadButton.setBounds(getWidth()/2 - 250, getHeight()/2 -125, 100, 25); //
    // setBounds cambia la posizione del componente e la dimensione
    // argomenti: int x, int y, int width, int height
    // getWidth restituisce la larghezza del componente considerato in pixels
    // getHeight restituisce l'altezza del componente considerato in pixels
    
    mAttackSlider.setBoundsRelative(startX, startY, dialWidth, dialHeight);
    // setBoundsRelative cambia la posizione e la dimensione del componente in termini frazionari rispetto la sua finestra di riferimento
    // float proportionalX, float proportionalY, float proportionalWidth, float proportionalHeight sono gli argomenti per posizione e dimensionamento
    
    mDecaySlider.setBoundsRelative (startX + dialWidth, startY, dialWidth, dialHeight);
    mSustainSlider.setBoundsRelative(startX + (dialWidth*2),startY, dialWidth, dialHeight);
    mReleaseSlider.setBoundsRelative(startX + (dialWidth*3), startY, dialWidth, dialHeight);
    
    mImageComponent.setBoundsRelative(0.0f, 0.0f, 1.0f, 1.0f);
    // setBoundsRelative è metodo della classe ImageComponent e modifica la posizione del componente e dimensiona in termini frazionari dalla dimensione originaria
}




// MAPPING PARAMETRI ADSR
/*
void MorphologyAudioProcessorEditor::sliderValueChanged(juce::Slider* slider) // sliderValueChanged è una funzione virtuale chiamata quando il valore dello slider è cambiato. // l'argomento è un puntatore * che intende che necessita di avere l'allocazione di memoria
{
    
    if (slider == &mAttackSlider) // necessario operatore & essendo riferito a un puntatore ad allocazione di memoria
    {
        audioProcessor.getADSRParams().attack = mAttackSlider.getValue(); // variabili ADSR sono pubbliche nel MorphologyAudioProcessor e permette accesso a queste utilizzando il riferimento al processo (processor reference)
        // attack è variabile definita in secondi (0.1f)
    
    }
    else if (slider == &mDecaySlider)
    {
        audioProcessor.getADSRParams().decay = mDecaySlider.getValue();
    }
    else if (slider ==&mSustainSlider)
    {
        audioProcessor.getADSRParams().sustain = mSustainSlider.getValue();
    }
    else if (slider == &mReleaseSlider)
    {
        audioProcessor.getADSRParams().release = mReleaseSlider.getValue();
    }
    
    audioProcessor.updateADSR(); // aggiorna inviluppo ADSR 
    
}
 */
