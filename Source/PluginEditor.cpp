#include "PluginProcessor.h"

class UniMPEEditor final : public juce::AudioProcessorEditor
{
public:
    explicit UniMPEEditor(juce::AudioProcessor& p) : AudioProcessorEditor(p)
    {
        setSize(820, 520);
        title.setText("UniMPE", juce::dontSendNotification);
        title.setFont(juce::Font(juce::FontOptions(28.0f, juce::Font::bold)));
        title.setColour(juce::Label::textColourId, juce::Colour(0xffeeeeee));
        addAndMakeVisible(title);

        subtitle.setText("by Mxzen  •  MPE MIDI Expression", juce::dontSendNotification);
        subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff9aa6ad));
        addAndMakeVisible(subtitle);

        status.setText("MIDI input: ready   •   MPE member channels: 2–16",
                       juce::dontSendNotification);
        status.setColour(juce::Label::textColourId, juce::Colour(0xff63d6c5));
        addAndMakeVisible(status);

        hint.setText("This starter build receives MPE MIDI from the host. "
                     "The piano-roll editor and internal VST instrument rack are not yet implemented.",
                     juce::dontSendNotification);
        hint.setJustificationType(juce::Justification::centred);
        hint.setColour(juce::Label::textColourId, juce::Colour(0xffc2cbd0));
        addAndMakeVisible(hint);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff171b20));
        g.setColour(juce::Colour(0xff252d34));
        g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(18), 12.0f);
        g.setColour(juce::Colour(0xff63d6c5));
        g.fillRoundedRectangle(28.0f, 92.0f, getWidth() - 56.0f, 2.5f, 1.0f);
        g.setColour(juce::Colour(0xff34414a));
        for (int i = 0; i < 12; ++i)
            g.drawHorizontalLine(170 + i * 22, 42.0f, getWidth() - 42.0f);
    }

    void resized() override
    {
        title.setBounds(34, 26, 250, 42);
        subtitle.setBounds(36, 66, 300, 22);
        status.setBounds(36, 112, getWidth() - 72, 30);
        hint.setBounds(70, 190, getWidth() - 140, 90);
    }

private:
    juce::Label title, subtitle, status, hint;
};

