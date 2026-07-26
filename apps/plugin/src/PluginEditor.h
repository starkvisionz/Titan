#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

#include "PluginProcessor.h"

namespace titan::plugin
{
/// Minimal 2D editor for the foundation: a waveform selector, ADSR sliders, and
/// a master gain slider, all bound to the processor's APVTS. The photorealistic
/// 3D hardware interface described in §4 is a dedicated later phase; this view
/// keeps the plugin usable and its parameters visible in the meantime.
class TitanAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit TitanAudioProcessorEditor(TitanAudioProcessor& processor);
    ~TitanAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    struct LabelledSlider
    {
        juce::Slider slider;
        juce::Label  label;
    };

    void configureRotary(LabelledSlider& control, const juce::String& text);

    TitanAudioProcessor& processor_;

    juce::Label    titleLabel_;
    juce::ComboBox waveformBox_;
    juce::Label    waveformLabel_;
    juce::ComboBox filterTypeBox_;
    juce::Label    filterTypeLabel_;
    juce::ComboBox lfoWaveBox_;
    juce::Label    lfoWaveLabel_;

    LabelledSlider attack_;
    LabelledSlider decay_;
    LabelledSlider sustain_;
    LabelledSlider release_;
    LabelledSlider cutoff_;
    LabelledSlider resonance_;
    LabelledSlider lfoRate_;
    LabelledSlider lfoCutoff_;
    LabelledSlider lfoPitch_;
    LabelledSlider gain_;

    std::unique_ptr<ComboAttachment>  waveformAttachment_;
    std::unique_ptr<ComboAttachment>  filterTypeAttachment_;
    std::unique_ptr<ComboAttachment>  lfoWaveAttachment_;
    std::unique_ptr<SliderAttachment> attackAttachment_;
    std::unique_ptr<SliderAttachment> decayAttachment_;
    std::unique_ptr<SliderAttachment> sustainAttachment_;
    std::unique_ptr<SliderAttachment> releaseAttachment_;
    std::unique_ptr<SliderAttachment> cutoffAttachment_;
    std::unique_ptr<SliderAttachment> resonanceAttachment_;
    std::unique_ptr<SliderAttachment> lfoRateAttachment_;
    std::unique_ptr<SliderAttachment> lfoCutoffAttachment_;
    std::unique_ptr<SliderAttachment> lfoPitchAttachment_;
    std::unique_ptr<SliderAttachment> gainAttachment_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TitanAudioProcessorEditor)
};
} // namespace titan::plugin
