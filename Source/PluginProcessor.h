#pragma once
#include <JuceHeader.h>
#include <vector>

class UniMPEAudioProcessor final : public juce::AudioProcessor
{
public:
    UniMPEAudioProcessor();

    const juce::String getName() const override;
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;
    double getTailLengthSeconds() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int) override;
    const juce::String getProgramName(int) override;
    void changeProgramName(int, const juce::String&) override;
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

private:
    struct Voice
    {
        int channel = 1, note = 60;
        float velocity = 0.8f, pressure = 0.5f, timbre = 0.5f;
        float pitchSemitones = 0.0f;
        double phase = 0.0, frequency = 440.0;
        bool active = false;
    };

    double currentSampleRate = 44100.0;
    std::vector<Voice> voices;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UniMPEAudioProcessor)
};
