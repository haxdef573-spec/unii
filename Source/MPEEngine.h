#pragma once
#include <JuceHeader.h>
#include "NoteModel.h"
#include <array>

namespace unimpe
{
// MPE Lower Zone helper. Channel 1 is master; member channels are 2..16.
// This class builds MIDI messages; a production sequencer must schedule them
// at sample-accurate offsets in the host process block.
class MPEEngine
{
public:
    static constexpr int masterChannel = 1;
    static constexpr int firstMemberChannel = 2;
    static constexpr int lastMemberChannel = 16;

    int allocateChannel()
    {
        for (int ch = firstMemberChannel; ch <= lastMemberChannel; ++ch)
            if (!busy[static_cast<size_t>(ch)]) {
                busy[static_cast<size_t>(ch)] = true;
                return ch;
            }
        return -1;
    }

    void releaseChannel(int channel)
    {
        if (channel >= firstMemberChannel && channel <= lastMemberChannel)
            busy[static_cast<size_t>(channel)] = false;
    }

    static juce::MidiMessage pitchBend(int channel, float normalized)
    {
        const int value = juce::jlimit(0, 16383,
            juce::roundToInt(8192.0f + (normalized * 2.0f - 1.0f) * 8191.0f));
        return juce::MidiMessage::pitchWheel(channel, value);
    }

    static juce::MidiMessage pressure(int channel, float normalized)
    {
        return juce::MidiMessage::channelPressureChange(
            channel, juce::jlimit(0, 127, juce::roundToInt(normalized * 127.0f)));
    }

    static juce::MidiMessage timbre(int channel, float normalized)
    {
        return juce::MidiMessage::controllerEvent(
            channel, 74, juce::jlimit(0, 127, juce::roundToInt(normalized * 127.0f)));
    }

    static juce::MidiMessage noteOn(int channel, int pitch, float velocity)
    {
        return juce::MidiMessage::noteOn(channel, pitch,
            juce::jlimit(0.0f, 1.0f, velocity));
    }

    static juce::MidiMessage noteOff(int channel, int pitch)
    {
        return juce::MidiMessage::noteOff(channel, pitch);
    }

private:
    std::array<bool, 17> busy {};
};
}
