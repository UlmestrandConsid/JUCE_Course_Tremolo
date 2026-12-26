#pragma once
#include <numbers>

namespace tremolo {
    class LfoVisualizer : public juce::Component {
    public:
        void paint (juce::Graphics& g) override {
            g.setColour(juce::Colours::mediumseagreen);
            g.strokePath(sine, juce::PathStrokeType{4.f});
        }

        void resized() override {
            sine.clear();
            drawSine();
        }

    private:
        juce::Path sine;

        void drawSine() {
            constexpr float pathOverscan{5.f};
            sine.startNewSubPath(-pathOverscan,mySine(-pathOverscan));
            for (const auto x : std::views::iota(1, getWidth()+pathOverscan)) {
                sine.lineTo(x,mySine(x));
            }
        }

        float mySine(const int x) const {
            const float phaseConstant{static_cast<float>(2.0*std::numbers::pi*5.0/getWidth())};
            const float amplitudeSlope{getHeight()*0.45f};
            const float amplitudeOffset = getHeight()*0.5f;
            return (std::sin(x*phaseConstant)*amplitudeSlope) + amplitudeOffset;
        }
    };
}
