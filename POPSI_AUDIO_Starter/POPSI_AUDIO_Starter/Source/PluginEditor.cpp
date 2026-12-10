#include "PluginEditor.h"

PopsiAudioProcessorEditor::PopsiAudioProcessorEditor (PopsiAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (900, 560);
    const juce::StringArray ids { "amount", "tone", "time", "width", "mix", "output",
                                  "freq1", "gain1", "q1", "freq2", "gain2", "q2",
                                  "freq3", "gain3", "q3", "freq4", "gain4", "q4" };
    for (auto id : ids)
    {
        auto* slider = sliders.add (new juce::Slider());
        slider->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 76, 20);
        slider->setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff9a72ff));
        slider->setColour (juce::Slider::thumbColourId, juce::Colour (0xff54c8ff));
        addAndMakeVisible (slider);
        attachments.add (new juce::AudioProcessorValueTreeState::SliderAttachment (
            audioProcessor.parameters, id, *slider));
        auto* label = labels.add (new juce::Label());
        label->setText (audioProcessor.parameters.getParameter(id)->getName(32), juce::dontSendNotification);
        label->setJustificationType (juce::Justification::centred);
        label->setColour (juce::Label::textColourId, juce::Colour (0xffd9d5e8));
        addAndMakeVisible (label);
    }
}

void PopsiAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff10101b));
    g.setColour (juce::Colour (0xff19192a));
    g.fillRoundedRectangle (16.0f, 16.0f, (float) getWidth() - 32.0f, (float) getHeight() - 32.0f, 18.0f);
    g.setColour (juce::Colour (0xff9a72ff));
    g.setFont (juce::Font (juce::FontOptions (25.0f, juce::Font::bold)));
    g.drawText (JucePlugin_Name, 34, 24, getWidth() - 68, 36, juce::Justification::centredLeft);
    g.setColour (juce::Colour (0xff54c8ff));
    g.drawText ("POPSI AUDIO  •  PROFESSIONAL SERIES", 36, 60, getWidth() - 72, 22, juce::Justification::centredLeft);
    auto graph = juce::Rectangle<float> (36.0f, 100.0f, (float) getWidth() - 72.0f, 250.0f);
    g.setColour (juce::Colour (0xff25253a));
    g.fillRoundedRectangle (graph, 10.0f);
    g.setColour (juce::Colour (0xff38384e));
    for (int i = 1; i < 10; ++i)
        g.drawVerticalLine ((int) (graph.getX() + graph.getWidth() * i / 10.0f), graph.getY(), graph.getBottom());
    for (int i = 1; i < 5; ++i)
        g.drawHorizontalLine ((int) (graph.getY() + graph.getHeight() * i / 5.0f), graph.getX(), graph.getRight());

    // Stylized EQ response preview. The EQ controls are fully functional; this curve is a visual guide.
    juce::Path curve;
    curve.startNewSubPath (graph.getX(), graph.getCentreY());
    for (int x = 1; x < 240; ++x)
    {
        const float t = x / 239.0f;
        const float px = graph.getX() + t * graph.getWidth();
        const float bump = std::sin (t * juce::MathConstants<float>::twoPi * 1.3f) * 17.0f
                         + std::sin (t * juce::MathConstants<float>::twoPi * 3.1f) * 8.0f;
        curve.lineTo (px, graph.getCentreY() - bump);
    }
    g.setColour (juce::Colour (0xff9a72ff));
    g.strokePath (curve, juce::PathStrokeType (2.5f));
    g.setColour (juce::Colour (0xffd9d5e8));
    g.setFont (13.0f);
    g.drawText ("20 Hz", (int) graph.getX() + 4, (int) graph.getBottom() - 22, 60, 18, juce::Justification::left);
    g.drawText ("1 kHz", (int) graph.getCentreX() - 30, (int) graph.getBottom() - 22, 60, 18, juce::Justification::centred);
    g.drawText ("20 kHz", (int) graph.getRight() - 64, (int) graph.getBottom() - 22, 60, 18, juce::Justification::right);
    g.setColour (juce::Colour (0xffa6a2b8));
    g.setFont (12.0f);
    g.drawText ("BASIC CLOUD-BUILD EDITION  •  AUDIO ENGINE PREVIEW", 36, getHeight() - 28, getWidth() - 72, 16, juce::Justification::centred);
}

void PopsiAudioProcessorEditor::resized()
{
    const int cols = 6, rows = 3;
    const int startY = 365, cellW = (getWidth() - 72) / cols, cellH = 58;
    for (int i = 0; i < sliders.size(); ++i)
    {
        const int row = i / cols, col = i % cols;
        const int x = 36 + col * cellW;
        const int y = startY + row * cellH;
        labels[i]->setBounds (x, y, cellW, 18);
        sliders[i]->setBounds (x + 4, y + 16, cellW - 8, 42);
    }
}
