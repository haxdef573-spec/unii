#include "PluginProcessor.h"
#include <algorithm>
#include <cmath>

UniMPEAudioProcessor::UniMPEAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output",
          juce::AudioChannelSet::stereo(), true))
{
}

const juce::String UniMPEAudioProcessor::getName() const { return "UniMPE"; }

void UniMPEAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    voices.clear();
}

void UniMPEAudioProcessor::releaseResources() { voices.clear(); }

void UniMPEAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                        juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    for (const auto metadata : midi)
    {
        const auto& msg = metadata.getMessage();
        const int ch = msg.getChannel();

        if (msg.isNoteOn())
        {
            Voice v;
            v.channel = ch;
            v.note = msg.getNoteNumber();
            v.velocity = msg.getFloatVelocity();
            v.frequency = juce::MidiMessage::getMidiNoteInHertz(v.note);
            v.active = true;
            voices.push_back(v);
        }
        else if (msg.isNoteOff())
        {
            for (auto& v : voices)
                if (v.active && v.channel == ch && v.note == msg.getNoteNumber())
                    v.active = false;
        }
        else if (msg.isPitchWheel())
        {
            const float norm = msg.getPitchWheelValue() / 16383.0f;
            for (auto& v : voices)
                if (v.active && v.channel == ch)
                    v.pitchSemitones = (norm * 2.0f - 1.0f) * 48.0f;
        }
        else if (msg.isChannelPressure())
        {
            for (auto& v : voices)
                if (v.active && v.channel == ch)
                    v.pressure = msg.getChannelPressureValue() / 127.0f;
        }
        else if (msg.isController() && msg.getControllerNumber() == 74)
        {
            for (auto& v : voices)
                if (v.active && v.channel == ch)
                    v.timbre = msg.getControllerValue() / 127.0f;
        }
    }

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        float out = 0.0f;
        for (auto& v : voices)
        {
            if (!v.active) continue;
            const double hz = v.frequency * std::pow(2.0, v.pitchSemitones / 12.0);
            const double increment = juce::MathConstants<double>::twoPi * hz / currentSampleRate;
            v.phase += increment;
            if (v.phase >= juce::MathConstants<double>::twoPi)
                v.phase -= juce::MathConstants<double>::twoPi;
            const float amp = v.velocity * (0.25f + 0.75f * v.pressure);
            out += static_cast<float>(std::sin(v.phase)) * amp * 0.12f;
        }
        for (int c = 0; c < buffer.getNumChannels(); ++c)
            buffer.setSample(c, sample, out);
    }

    voices.erase(std::remove_if(voices.begin(), voices.end(),
        [](const Voice& v) { return !v.active; }), voices.end());
}

juce::AudioProcessorEditor* UniMPEAudioProcessor::createEditor()
{
    return new UniMPEEditor(*this);
}

bool UniMPEAudioProcessor::hasEditor() const { return true; }
double UniMPEAudioProcessor::getTailLengthSeconds() const { return 0.0; }
bool UniMPEAudioProcessor::acceptsMidi() const { return true; }
bool UniMPEAudioProcessor::producesMidi() const { return false; }
bool UniMPEAudioProcessor::isMidiEffect() const { return false; }
int UniMPEAudioProcessor::getNumPrograms() { return 1; }
int UniMPEAudioProcessor::getCurrentProgram() { return 0; }
void UniMPEAudioProcessor::setCurrentProgram(int) {}
const juce::String UniMPEAudioProcessor::getProgramName(int) { return {}; }
void UniMPEAudioProcessor::changeProgramName(int, const juce::String&) {}
void UniMPEAudioProcessor::getStateInformation(juce::MemoryBlock& dest) { dest.reset(); }
void UniMPEAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new UniMPEAudioProcessor();
}
