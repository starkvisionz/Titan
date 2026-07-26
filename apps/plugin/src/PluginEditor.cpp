#include "PluginEditor.h"

namespace titan::plugin
{
namespace
{
constexpr int kWidth        = 720;
constexpr int kHeight        = 380;
constexpr int kMargin        = 16;
constexpr int kHeaderHeight  = 48;
constexpr int kLabelHeight   = 18;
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

    lfoWaveLabel_.setText("LFO", juce::dontSendNotification);
    lfoWaveLabel_.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(lfoWaveLabel_);

    lfoWaveBox_.addItemList({"Sine", "Triangle", "Saw", "Square", "S&H"}, 1);
    addAndMakeVisible(lfoWaveBox_);
    lfoWaveAttachment_ = std::make_unique<ComboAttachment>(
        apvts, TitanAudioProcessor::kParamLfoWave, lfoWaveBox_);

    configureRotary(attack_, "Attack");
    configureRotary(decay_, "Decay");
    configureRotary(sustain_, "Sustain");
    configureRotary(release_, "Release");
    configureRotary(cutoff_, "Cutoff");
    configureRotary(resonance_, "Reso");
    configureRotary(lfoRate_, "LFO Rate");
    configureRotary(lfoCutoff_, "LFO>Cut");
    configureRotary(lfoPitch_, "LFO>Pitch");
    configureRotary(gain_, "Gain");

    attackAttachment_    = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamAttack, attack_.slider);
    decayAttachment_     = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamDecay, decay_.slider);
    sustainAttachment_   = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamSustain, sustain_.slider);
    releaseAttachment_   = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamRelease, release_.slider);
    cutoffAttachment_    = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamCutoff, cutoff_.slider);
    resonanceAttachment_ = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamResonance, resonance_.slider);
    lfoRateAttachment_   = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamLfoRate, lfoRate_.slider);
    lfoCutoffAttachment_ = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamLfoCutoff, lfoCutoff_.slider);
    lfoPitchAttachment_  = std::make_unique<SliderAttachment>(apvts, TitanAudioProcessor::kParamLfoPitch, lfoPitch_.slider);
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

    // Header: title on the left, three selectors (Osc / Filter / LFO) filling
    // the rest in equal thirds.
    auto header = area.removeFromTop(kHeaderHeight);
    titleLabel_.setBounds(header.removeFromLeft(110));

    struct Selector { juce::Label* label; juce::ComboBox* box; };
    Selector selectors[] = {
        {&waveformLabel_,   &waveformBox_},
        {&filterTypeLabel_, &filterTypeBox_},
        {&lfoWaveLabel_,    &lfoWaveBox_},
    };
    const int selWidth = header.getWidth() / 3;
    for (auto& s : selectors)
    {
        auto cell = header.removeFromLeft(selWidth);
        s.label->setBounds(cell.removeFromLeft(52));
        s.box->setBounds(cell.reduced(4, 8));
    }

    area.removeFromTop(kMargin);

    // Two rows of knobs. Row 1: amp envelope + filter. Row 2: LFO + output.
    LabelledSlider* row1[] = {&attack_, &decay_, &sustain_, &release_, &cutoff_, &resonance_};
    LabelledSlider* row2[] = {&lfoRate_, &lfoCutoff_, &lfoPitch_, &gain_};

    const int rowHeight = area.getHeight() / 2;

    auto layoutRow = [](juce::Rectangle<int> row, LabelledSlider** controls, int count)
    {
        const int columnWidth = row.getWidth() / count;
        for (int i = 0; i < count; ++i)
        {
            auto column = row.removeFromLeft(columnWidth);
            controls[i]->label.setBounds(column.removeFromTop(kLabelHeight));
            controls[i]->slider.setBounds(column.reduced(4));
        }
    };

    layoutRow(area.removeFromTop(rowHeight), row1, 6);
    layoutRow(area, row2, 4);
}
} // namespace titan::plugin
