#include "PluginEditor.h"

namespace titan::plugin
{
namespace
{
constexpr int kWidth        = 720;
constexpr int kHeight       = 260;
constexpr int kMargin       = 16;
constexpr int kHeaderHeight = 48;
} // namespace

TitanAudioProcessorEditor::TitanAudioProcessorEditor(TitanAudioProcessor& processor)
    : juce::AudioProcessorEditor(&processor), processor_(processor)
{
    auto& apvts = processor_.getValueTreeState();

    titleLabel_.setText("TITAN", juce::dontSendNotification);
    titleLabel_.setFont(juce::Font(28.0f, juce::Font::bold));
    titleLabel_.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(titleLabel_);

    waveformLabel_.setText("Waveform", juce::dontSendNotification);
    waveformLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(waveformLabel_);

    waveformBox_.addItemList({"Sine", "Saw", "Square", "Triangle"}, 1);
    addAndMakeVisible(waveformBox_);
    waveformAttachment_ = std::make_unique<ComboAttachment>(
        apvts, TitanAudioProcessor::kParamWaveform, waveformBox_);

    filterTypeLabel_.setText("Filter", juce::dontSendNotification);
    filterTypeLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(filterTypeLabel_);

    filterTypeBox_.addItemList({"Low Pass", "High Pass", "Band Pass", "Notch"}, 1);
    addAndMakeVisible(filterTypeBox_);
    filterTypeAttachment_ = std::make_unique<ComboAttachment>(
        apvts, TitanAudioProcessor::kParamFilterType, filterTypeBox_);

    configureRotary(attack_, "Attack");
    configureRotary(decay_, "Decay");
    configureRotary(sustain_, "Sustain");
    configureRotary(release_, "Release");
    configureRotary(cutoff_, "Cutoff");
    configureRotary(resonance_, "Reso");
    configureRotary(gain_, "Gain");

    attackAttachment_    = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamAttack, attack_.slider);
    decayAttachment_     = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamDecay, decay_.slider);
    sustainAttachment_   = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamSustain, sustain_.slider);
    releaseAttachment_   = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamRelease, release_.slider);
    cutoffAttachment_    = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamCutoff, cutoff_.slider);
    resonanceAttachment_ = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamResonance, resonance_.slider);
    gainAttachment_      = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamGain, gain_.slider);

    setSize(kWidth, kHeight);
}

void TitanAudioProcessorEditor::configureRotary(LabelledSlider& control, const juce::String& text)
{
    control.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    control.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    addAndMakeVisible(control.slider);

    control.label.setText(text, juce::dontSendNotification);
    control.label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(control.label);
}

void TitanAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1b1d22));
    g.setColour(juce::Colour(0xff2a2d34));
    g.fillRect(getLocalBounds().removeFromTop(kHeaderHeight + kMargin));
}

void TitanAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(kMargin);

    auto header = area.removeFromTop(kHeaderHeight);
    titleLabel_.setBounds(header.removeFromLeft(120));

    // Filter selector on the right of the header, waveform selector next to it.
    auto filterArea = header.removeFromRight(180);
    filterTypeLabel_.setBounds(filterArea.removeFromLeft(50));
    filterTypeBox_.setBounds(filterArea.reduced(4, 8));

    auto waveformArea = header.removeFromRight(200);
    waveformLabel_.setBounds(waveformArea.removeFromLeft(80));
    waveformBox_.setBounds(waveformArea.reduced(4, 8));

    area.removeFromTop(kMargin);

    // Seven equal columns: A, D, S, R, Cutoff, Reso, Gain.
    LabelledSlider* controls[] = {&attack_, &decay_, &sustain_, &release_,
                                  &cutoff_, &resonance_, &gain_};
    const int columnWidth = area.getWidth() / 7;

    for (auto* control : controls)
    {
        auto column = area.removeFromLeft(columnWidth);
        control->label.setBounds(column.removeFromTop(18));
        control->slider.setBounds(column.reduced(4));
    }
}
} // namespace titan::plugin
