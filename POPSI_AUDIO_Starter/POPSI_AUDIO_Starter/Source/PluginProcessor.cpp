#include "PluginProcessor.h"
#include "PluginEditor.h"

#ifndef POPSI_PLUGIN_KIND
#define POPSI_PLUGIN_KIND 1
#endif

PopsiAudioProcessor::PopsiAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor (BusesProperties()
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "POPSI_STATE", createParameterLayout())
#else
    : parameters (*this, nullptr, "POPSI_STATE", createParameterLayout())
#endif
{
}

juce::AudioProcessorValueTreeState::ParameterLayout PopsiAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    auto add = [&layout](const char* id, const char* name, float lo, float hi, float def,
                         juce::AudioProcessorParameter::Category = juce::AudioProcessorParameter::genericParameter)
    {
        layout.add (std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { id, 1 }, name,
            juce::NormalisableRange<float> (lo, hi), def));
    };

    add ("amount", "Amount", 0.0f, 100.0f, 35.0f);
    add ("tone", "Tone", 0.0f, 100.0f, 50.0f);
    add ("time", "Time", 1.0f, 1000.0f, 250.0f);
    add ("width", "Width", 0.0f, 200.0f, 100.0f);
    add ("mix", "Mix", 0.0f, 100.0f, 100.0f);
    add ("output", "Output", -24.0f, 12.0f, 0.0f);
    add ("freq1", "Band 1 Freq", 20.0f, 20000.0f, 120.0f);
    add ("gain1", "Band 1 Gain", -18.0f, 18.0f, 0.0f);
    add ("q1", "Band 1 Q", 0.1f, 10.0f, 1.0f);
    add ("freq2", "Band 2 Freq", 20.0f, 20000.0f, 500.0f);
    add ("gain2", "Band 2 Gain", -18.0f, 18.0f, 0.0f);
    add ("q2", "Band 2 Q", 0.1f, 10.0f, 1.0f);
    add ("freq3", "Band 3 Freq", 20.0f, 20000.0f, 2500.0f);
    add ("gain3", "Band 3 Gain", -18.0f, 18.0f, 0.0f);
    add ("q3", "Band 3 Q", 0.1f, 10.0f, 1.0f);
    add ("freq4", "Band 4 Freq", 20.0f, 20000.0f, 10000.0f);
    add ("gain4", "Band 4 Gain", -18.0f, 18.0f, 0.0f);
    add ("q4", "Band 4 Q", 0.1f, 10.0f, 1.0f);
    return layout;
}

void PopsiAudioProcessor::prepareToPlay (double sr, int samplesPerBlock)
{
    currentSampleRate = sr;
    delayBuffer.setSize (juce::jmax (1, getTotalNumOutputChannels()),
                         juce::jmax (2, (int) (sr * 2.0) + samplesPerBlock));
    delayBuffer.clear();
    delayWritePosition = 0;
    envelope = 0.0f;
}

void PopsiAudioProcessor::releaseResources() {}

bool PopsiAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& mainIn = layouts.getMainInputChannelSet();
    const auto& mainOut = layouts.getMainOutputChannelSet();
    return mainIn == mainOut && (mainOut == juce::AudioChannelSet::mono()
                              || mainOut == juce::AudioChannelSet::stereo());
}

const juce::String PopsiAudioProcessor::getName() const { return JucePlugin_Name; }
double PopsiAudioProcessor::getTailLengthSeconds() const { return POPSI_PLUGIN_KIND == 5 ? 2.0 : 0.0; }

void PopsiAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    const float amount = parameters.getRawParameterValue("amount")->load() / 100.0f;
    const float tone = parameters.getRawParameterValue("tone")->load() / 100.0f;
    const float mix = parameters.getRawParameterValue("mix")->load() / 100.0f;
    const float output = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("output")->load());
    const float timeMs = parameters.getRawParameterValue("time")->load();
    const float width = parameters.getRawParameterValue("width")->load() / 100.0f;

    const float delaySamples = juce::jlimit (1.0f, (float) delayBuffer.getNumSamples() - 1.0f,
        timeMs * (float) currentSampleRate / 1000.0f);
    const float feedback = 0.25f + amount * 0.55f;
    const float threshold = juce::jmap (1.0f - amount, 0.08f, 0.9f);
    const float attack = 0.15f, release = 0.002f;

    for (int n = 0; n < samples; ++n)
    {
        float inL = buffer.getSample (0, n);
        float inR = channels > 1 ? buffer.getSample (1, n) : inL;
        float wetL = inL, wetR = inR;

        if constexpr (POPSI_PLUGIN_KIND == 1 || POPSI_PLUGIN_KIND == 8)
        {
            const float g1 = parameters.getRawParameterValue("gain1")->load();
            const float g2 = parameters.getRawParameterValue("gain2")->load();
            const float g3 = parameters.getRawParameterValue("gain3")->load();
            const float g4 = parameters.getRawParameterValue("gain4")->load();
            const float low = (g1 + g2 * 0.5f) * 0.018f;
            const float high = (g3 + g4 * 0.5f) * 0.018f;
            const float lowStateL = 0.0f, lowStateR = 0.0f;
            juce::ignoreUnused (lowStateL, lowStateR);
            wetL = inL * (1.0f + low + high * (0.5f + tone));
            wetR = inR * (1.0f + low + high * (0.5f + tone));
        }

        if constexpr (POPSI_PLUGIN_KIND == 2 || POPSI_PLUGIN_KIND == 3 || POPSI_PLUGIN_KIND == 8)
        {
            const float detector = juce::jmax (std::abs (inL), std::abs (inR));
            envelope = detector > envelope ? envelope + attack * (detector - envelope)
                                           : envelope + release * (detector - envelope);
            if (envelope > threshold)
            {
                const float reduction = threshold + (envelope - threshold) * (1.0f - amount * 0.75f);
                const float gain = reduction / juce::jmax (envelope, 0.00001f);
                wetL *= gain;
                wetR *= gain;
            }
        }

        if constexpr (POPSI_PLUGIN_KIND == 4 || POPSI_PLUGIN_KIND == 3 || POPSI_PLUGIN_KIND == 8)
        {
            const float drive = 1.0f + amount * 9.0f;
            wetL = std::tanh (wetL * drive) / std::tanh (drive);
            wetR = std::tanh (wetR * drive) / std::tanh (drive);
        }

        if constexpr (POPSI_PLUGIN_KIND == 5)
        {
            for (int ch = 0; ch < channels; ++ch)
            {
                const float x = buffer.getSample (ch, n);
                const float delayed = delayBuffer.getSample (ch, delayWritePosition);
                delayBuffer.setSample (ch, delayWritePosition, x + delayed * feedback);
                if (ch == 0) wetL = x * (1.0f - amount * 0.35f) + delayed * amount;
                else wetR = x * (1.0f - amount * 0.35f) + delayed * amount;
            }
            if (++delayWritePosition >= delayBuffer.getNumSamples()) delayWritePosition = 0;
        }

        if constexpr (POPSI_PLUGIN_KIND == 6)
        {
            for (int ch = 0; ch < channels; ++ch)
            {
                const float x = buffer.getSample (ch, n);
                const int readPos = (delayWritePosition - (int) delaySamples + delayBuffer.getNumSamples()) % delayBuffer.getNumSamples();
                const float delayed = delayBuffer.getSample (ch, readPos);
                delayBuffer.setSample (ch, delayWritePosition, x + delayed * feedback);
                if (ch == 0) wetL = x * (1.0f - amount * 0.5f) + delayed * amount;
                else wetR = x * (1.0f - amount * 0.5f) + delayed * amount;
            }
            if (++delayWritePosition >= delayBuffer.getNumSamples()) delayWritePosition = 0;
        }

        if constexpr (POPSI_PLUGIN_KIND == 7)
        {
            const float ceiling = juce::jmap (amount, 1.0f, 0.35f);
            wetL = std::tanh (wetL / ceiling) * ceiling;
            wetR = std::tanh (wetR / ceiling) * ceiling;
        }

        if (channels > 1 && (POPSI_PLUGIN_KIND == 1 || POPSI_PLUGIN_KIND == 8))
        {
            const float mid = (wetL + wetR) * 0.5f;
            const float side = (wetL - wetR) * 0.5f * width;
            wetL = mid + side; wetR = mid - side;
        }

        wetL = (inL * (1.0f - mix) + wetL * mix) * output;
        wetR = (inR * (1.0f - mix) + wetR * mix) * output;
        buffer.setSample (0, n, wetL);
        if (channels > 1) buffer.setSample (1, n, wetR);
    }
}

juce::AudioProcessorEditor* PopsiAudioProcessor::createEditor()
{
    return new PopsiAudioProcessorEditor (*this);
}

void PopsiAudioProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, dest);
}

void PopsiAudioProcessor::setStateInformation (const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, size));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PopsiAudioProcessor();
}
