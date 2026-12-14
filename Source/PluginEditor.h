
/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class MorphologyAudioProcessorEditor  : public juce::AudioProcessorEditor
                                        //public juce::Slider::Listener // classe Listener per ereditare i dati degli slider

{
public:
    MorphologyAudioProcessorEditor (MorphologyAudioProcessor&);
    ~MorphologyAudioProcessorEditor() override;
‰
    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    
    //void sliderValueChanged (juce::Slider* slider) override; // non compila ma implementa la funzione, allocare un oggetto di una classe astratta, implementa un metodo puramente virtuale del cambiamento del parametro dello slider // override ci fa sapere che non è parte della funziona già fatta sopra ma prevale un ordine la parte di funzione scritta nella classe che sta ereditando
    
    

private:
    // Questo riferimento è fornito come metodo rapido per consentire all'editor di
    // accedere all'oggetto processore che lo ha creato.
    
    juce::TextButton mLoadButton {"File"}; // creo oggetto di tipo button per caricamento nella GUI
    
    juce::Slider mAttackSlider, mDecaySlider, mSustainSlider, mReleaseSlider; // Slider è una classe per la creazione di controllori per la modifica di parametri
    
    juce::Label mAttackLabel, mDecayLabel, mSustainLabel, mReleaseLabel; // Label è una classe per la creazione delle etichette come stringhe di testo
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mAttackAttachment; // un unico puntatore del tipo AudioProcessorValueTreeState SliderAttachment chiamato arbitrariamente mAttackAttachment;
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mDecayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mSustainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mReleaseAttachment;
    
    juce::ImageComponent mImageComponent;
    // ImageComponent è una classe che visualizza un'immagine
    
    MorphologyAudioProcessor& audioProcessor; // MorphologyAudioProcessor è membro della classe in PluginProcessor.h, & indica il riferimento e non che stiamo creando un processo o oggetto, intende che vuole comunicare con un particolare con un processore che abbiamo già creato

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MorphologyAudioProcessorEditor)
};

