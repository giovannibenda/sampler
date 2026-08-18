// Il PluginProcessor.h è il punto in cui l'audio è processato, richiamato

/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
*/
class MorphologyAudioProcessor  : public juce::AudioProcessor,// eredita la classe AudioProcessor
                                  public juce::ValueTree::Listener // eredita la classe ValueTree::Listener
{
public:
    //============================================================================== 
    MorphologyAudioProcessor();
    ~MorphologyAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void loadFile(); // creo funzione caricamento file
    
    void updateADSR(); // update ADSR è nella sezione pubblica dell'AudioProcessor
    
    juce::ADSR::Parameters& getADSRParams() {return mADSRParams;} // non una copia dell'oggetto privatojuce::AudioProcessorValueTreeStatettenuto tramite l'operatore & dell'oggetto mADSRParams in particolare.
    juce::AudioProcessorValueTreeState& getAPVTS() { return mAPVTS; } //& è riferimento (reference) a oggetto AudioProcessorValueTreeState
    // questo permette di rendere pubblico mAPVTS presente in privato
    //juce::File file;
    
    
private:
    // creo sintetizzatore
    //Utilizzo Classe Synthesiser, classe basilare per eseguire note
    juce::Synthesiser mSampler; //Synthesiser è la classe, mSampler è oggetto con nome arbitrario (ovvero un campione sonoro) della classe Synthesiser può contenere sia il SynthesiserSound o il SamplerSound
    const int mNumVoices {3};
    
    juce::File file;
    
    juce::ADSR::Parameters mADSRParams;// Oggetto parametro ADSR
    //juce::File myfile; // oggetto file myfile
    
    juce::AudioFormatManager mFormatManager; // registri dei formati audio basilari
    juce::AudioFormatReader* mFormatReader {nullptr}; // lettura del campione per il flusso sonoro // il pointer * in AudioFormatReader* viene aggiunto perchè nel caso in cui scelga un altro file venga evitato di eliminare lo stesso lettore in modo da poter metterci qualcos'altro // nullptr indica valore di puntatore nullo, non punta a nessun oggetto
    
    //juce::AudioProcessorValueTreeState myValueTree;
    
    
    juce::AudioProcessorValueTreeState mAPVTS; // AudioProcessorValueTreeState è una classe contenente ValueTree che viene usata per gestire l'intero programma dell' AudioProcessor
    // ValueTree (classe) è una potente struttura ad albero che può essere usata per contenere dati in forma libera, e il quale può gestire il proprio funzionamento in anullamento o ripetizione
    // AudioProcessor (classe) è la classe basilare per il processamento audio delle classi o plugins
    juce::AudioProcessorValueTreeState::ParameterLayout createParameters(); // funzione della classe relativa
    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged, const juce::Identifier& property) override;
    // ValueTreePropertyChanged è un metodo della classe ValueTree::Listener chiamato quando le proprietà di questo "albero" sono cambiate.
    // ValueTree::Listener è la classe per gli eventi che avvengono in ValueTree
    
    std::atomic<bool> mShouldUpdate { false }; // variabile di tipo atomic con funzione boolean di default false, una forma di protezione nella callback audio, atomic previene conflitti nel caso in cui qualcosa venga modificato negli altri thread
    
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MorphologyAudioProcessor)
};
