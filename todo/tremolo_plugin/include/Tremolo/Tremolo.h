#pragma once

namespace tremolo {
    class Tremolo {
    public:
        enum class LfoWaveform : size_t {
            sine = 0,
            triangle = 1,
        };

        Tremolo() {
            for (auto& lfo : lfos) {
                lfo.setFrequency(5.f /* Hz */, true);
            }
        }

        void prepare(double sampleRate, int expectedMaxFramesPerBlock) {
            const juce::dsp::ProcessSpec processSpec{
                .sampleRate = sampleRate,
                .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
                .numChannels = 1u,
            };
            for (auto& lfo : lfos) {
                lfo.prepare(processSpec);
            }
        }

        void setLfoWaveform(const LfoWaveform waveform) noexcept {
            jassert(waveform == LfoWaveform::sine || waveform == LfoWaveform::triangle);
            currentLfo = waveform;
        }

        void process(juce::AudioBuffer<float> &buffer) noexcept {
            updateLfoWaveform();
            // for each frame
            for (const auto frameIndex: std::views::iota(0, buffer.getNumSamples())) {
                // TODO: generate the LFO value
                const auto lfoValue = getNextLfoValue();
                constexpr auto modulationDepth = 0.4f;
                const auto modulationValue = (modulationDepth * lfoValue) + 1.f;

                // TODO: calculate the modulation value


                // for each channel sample in the frame
                for (const auto channelIndex:
                     std::views::iota(0, buffer.getNumChannels())) {
                    // get the input sample
                    const auto inputSample = buffer.getSample(channelIndex, frameIndex);

                    // TODO: modulate the sample
                    const auto outputSample = inputSample * modulationValue;

                    // set the output sample
                    buffer.setSample(channelIndex, frameIndex, outputSample);
                }
            }
        }

        void reset() noexcept {
            for (auto& lfo : lfos) {
                lfo.reset();
            }
        }

    private:
        // You should put class members and private functions here

        static float triangle(const float phase) noexcept {
            const auto ft = phase / juce::MathConstants<float>::twoPi;
            return (4.f * std::abs(ft - std::floor(ft + 0.5))) - 1.f;
        }

        float getNextLfoValue() {
            return lfos[juce::toUnderlyingType(currentLfo)].processSample(0.f);
        }

        void updateLfoWaveform() {
            if (currentLfo != lfoToSet) {
                currentLfo = lfoToSet;
            }
        }

        std::array<juce::dsp::Oscillator<float>, 2u> lfos{
            juce::dsp::Oscillator<float> { [](auto phase) { return std::sin(phase); }},
            juce::dsp::Oscillator<float> {triangle},
        };

        LfoWaveform currentLfo = LfoWaveform::sine;
        LfoWaveform lfoToSet = LfoWaveform::sine;
    };
} // namespace tremolo
