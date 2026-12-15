
namespace tremolo {
  namespace {
    auto& appParameterToProcessor(juce::AudioProcessor& processor, auto parameter) {
      auto& parameterReference = *parameter;
      processor.addParameter(parameter.release());
      return parameterReference;
    }

    juce::AudioParameterFloat& createModulationRateParameter(juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      auto parameter = std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"modulation.rate", versionHint},
        "Modulation rate",
        juce::NormalisableRange<float>{0.1f, 20.0f, 0.01f, 0.4f, },
        5.f,
        juce::AudioParameterFloatAttributes{}.withLabel("Hz"));
      return appParameterToProcessor(processor, std::move(parameter));
    }

    juce::AudioParameterFloat& createGainParameter(juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      auto parameter = std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"gain.value", versionHint},
        "Gain",
        juce::NormalisableRange<float>{-12.f, 12.f, 0.1f, 1.f, },
        0.f,
        juce::AudioParameterFloatAttributes{}.withLabel("dB"));
      return appParameterToProcessor(processor, std::move(parameter));
    }

    juce::AudioParameterBool& createBypassedParameter(juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      auto parameter = std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID{"bypassed", versionHint},
        "Bypass",
        false);
      return appParameterToProcessor(processor, std::move(parameter));
    }

  }
Parameters::Parameters(juce::AudioProcessor& processor)
// TODO: create parameters
// TODO: retrieve references to parameters
// TODO: add parameters to the processor
  : rate{createModulationRateParameter(processor)},
    gain{createGainParameter(processor)},
    bypassed{createBypassedParameter(processor)}
{
}
}  // namespace tremolo
