#pragma once
#include <numbers>

namespace tremolo {

    class LfoVisualizer : public juce::Component {
    public:
        void paint (juce::Graphics& g) override {
            g.setColour(juce::Colours::mediumseagreen);
            g.strokePath(wave, juce::PathStrokeType{lfoStrokeWidth});
        }

        void resized() override {
            wave.clear();
            drawWave();
        }

        void setLfoWaveform(Tremolo::LfoWaveform newWaveform) {
            waveform = newWaveform;
        }

        void setStrokeWidth(const float newCurveWidth) {
            lfoStrokeWidth = newCurveWidth;
        }

    private:
        juce::Path wave;
        Tremolo::LfoWaveform waveform{Tremolo::LfoWaveform::sine};
        float lfoStrokeWidth{4};

        void drawWave() {
            constexpr float pathOverscan{5.f};
            wave.startNewSubPath(-pathOverscan,myWave(-pathOverscan));
            for (const auto x : std::views::iota(1, getWidth()+pathOverscan)) {
                wave.lineTo(x,myWave(x));
            }
        }

        float myWave(const int x) const {
            const float phaseConstant{static_cast<float>(juce::MathConstants<float>::twoPi*5.0/getWidth())};
            const float amplitudeSlope{getHeight()*0.45f};
            const float amplitudeOffset = getHeight()*0.5f;
            if (waveform == Tremolo::LfoWaveform::sine) {
                return (std::sin(x*phaseConstant)*amplitudeSlope) + amplitudeOffset;
            } else {
                return (Tremolo::triangle(x*phaseConstant)*amplitudeSlope) + amplitudeOffset;
            }

        }
    };
}
