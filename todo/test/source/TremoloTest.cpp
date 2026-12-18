#include "TestUtils.h"
#include <gtest/gtest.h>
#include <tremolo_plugin/tremolo_plugin.h>

#include <wolfsound/file/wolfsound_WavFileWriter.hpp>
#include <wolfsound/dsp/wolfsound_testSignals.hpp>

namespace tremolo {
namespace {
void extractLfo(Tremolo& tremolo, juce::AudioBuffer<float>& bufferToUse) {
  juce::dsp::AudioBlock<float> block{bufferToUse};
  block.fill(1.f);
  tremolo.process(bufferToUse);
  block.subtract(1.f);
}
}  // namespace

/** This test extracts the LFO used by the Tremolo effect and saves it to a WAV
 * file "lfo.wav".
 *
 * You can find the file in the same folder where the test executable resides,
 * most probably [CMake binary dir]/test/.
 *
 * The LFO rate is not changed; thus, the one set in Tremolo's constructor will
 * be used.
 */
TEST(Tremolo, ExtractLfo) {
  for (const auto lfoWaveform :
       {Tremolo::LfoWaveform::sine, Tremolo::LfoWaveform::triangle}) {
    Tremolo testee;
    constexpr auto sampleRate = 48000.0;
    testee.setLfoWaveform(lfoWaveform);
    testee.prepare(sampleRate, static_cast<int>(sampleRate));

    juce::AudioBuffer<float> buffer;
    buffer.setSize(1, static_cast<int>(sampleRate));

    extractLfo(testee, buffer);

    const auto* const fileName = lfoWaveform == Tremolo::LfoWaveform::sine
                                     ? "sineLfo.wav"
                                     : "triangleLfo.wav";

    wolfsound::WavFileWriter::writeToFile(
        getFileOutputPath(fileName),
        juce::Span{buffer.getReadPointer(0),
                   static_cast<size_t>(buffer.getNumSamples())},
        wolfsound::Frequency{sampleRate});
  }
}

/** This test extracts the LFO used by the Tremolo effect while modulation depth
 * changes mid-processing, and saves it to "smoothedLfoDepth.wav".
 *
 * You can find the file in the same folder where the test executable resides,
 * most probably [CMake binary dir]/test/.
 *
 * The LFO rate is not changed; thus, the one set in Tremolo's constructor will
 * be used.
 */
TEST(Tremolo, LfoWaveformTransitionIsSmooth) {
  Tremolo testee;
  constexpr auto sampleRate = 48000.0;
  constexpr auto channelCount = 1;
  constexpr auto blockSizeSeconds = 1;
  constexpr auto blockSizeSamples =
      static_cast<int>(blockSizeSeconds * sampleRate);
  testee.prepare(sampleRate, blockSizeSamples);

  juce::AudioBuffer<float> outputBuffer;
  constexpr auto recordingLengthSamples = 2 * blockSizeSamples;
  outputBuffer.setSize(channelCount, recordingLengthSamples);

  juce::AudioBuffer<float> processBuffer;
  processBuffer.setSize(channelCount, blockSizeSamples);

  testee.setLfoWaveform(Tremolo::LfoWaveform::sine);
  extractLfo(testee, processBuffer);
  outputBuffer.copyFrom(0, 0, processBuffer, 0, 0, blockSizeSamples);
  testee.setLfoWaveform(Tremolo::LfoWaveform::triangle);
  extractLfo(testee, processBuffer);
  outputBuffer.copyFrom(0, blockSizeSamples, processBuffer, 0, 0,
                        blockSizeSamples);

  wolfsound::WavFileWriter::writeToFile(
      getFileOutputPath("smoothedLfo.wav"),
      juce::Span{outputBuffer.getReadPointer(0),
                 static_cast<size_t>(outputBuffer.getNumSamples())},
      wolfsound::Frequency{sampleRate});
}

/** This test extracts the LFO used by the Tremolo effect switching the LFO
 * shape mid-processing, and saves it to a WAV file "smoothedLfo.wav".
 *
 * You can find the file in the same folder where the test executable resides,
 * most probably [CMake binary dir]/test/.
 *
 * The LFO rate is not changed; thus, the one set in Tremolo's constructor will
 * be used.
 */
TEST(Tremolo, LfoDepthTransitionIsSmooth) {
    Tremolo testee;
    constexpr auto sampleRate = 48000.0;
    constexpr auto channelCount = 1;
    constexpr auto blockSizeSeconds = 1;
    constexpr auto blockSizeSamples =
        static_cast<int>(blockSizeSeconds * sampleRate);
    testee.prepare(sampleRate, blockSizeSamples);

    juce::AudioBuffer<float> outputBuffer;
    constexpr auto recordingLengthSamples = 2 * blockSizeSamples;
    outputBuffer.setSize(channelCount, recordingLengthSamples);

    juce::AudioBuffer<float> processBuffer;
    processBuffer.setSize(channelCount, blockSizeSamples);

    testee.setModulationDepth(0.1f);
    extractLfo(testee, processBuffer);
    outputBuffer.copyFrom(0, 0, processBuffer, 0, 0, blockSizeSamples);
    testee.setModulationDepth(1.f);
    extractLfo(testee, processBuffer);
    outputBuffer.copyFrom(0, blockSizeSamples, processBuffer, 0, 0,
                          blockSizeSamples);

    wolfsound::WavFileWriter::writeToFile(
        getFileOutputPath("smoothedLfoDepth.wav"),
        juce::Span{outputBuffer.getReadPointer(0),
                   static_cast<size_t>(outputBuffer.getNumSamples())},
        wolfsound::Frequency{sampleRate});
}

TEST(Tremolo, ModulationDepthSmoothingAdvancesPerSample) {
  constexpr auto sampleRate = 48000.0;
  constexpr auto smoothingTimeSeconds = 0.01;
  constexpr auto smoothingSamples =
      static_cast<int>(sampleRate * smoothingTimeSeconds);

  Tremolo testee;
  Tremolo fullDepthReference;
  testee.prepare(sampleRate, smoothingSamples);
  fullDepthReference.prepare(sampleRate, smoothingSamples);

  testee.setModulationDepth(0.1f);
  fullDepthReference.setModulationDepth(1.f);

  juce::AudioBuffer<float> testBuffer;
  juce::AudioBuffer<float> referenceBuffer;
  testBuffer.setSize(1, smoothingSamples);
  referenceBuffer.setSize(1, smoothingSamples);

  juce::dsp::AudioBlock<float>{testBuffer}.fill(1.f);
  extractLfo(testee, testBuffer);
  extractLfo(fullDepthReference, referenceBuffer);

  testee.setModulationDepth(1.f);
  juce::dsp::AudioBlock<float>{testBuffer}.fill(1.f);
  testee.process(testBuffer);
  extractLfo(fullDepthReference, referenceBuffer);

  for (auto sample = 0; sample < smoothingSamples; ++sample) {
    const auto expectedDepth =
        0.1f + 0.9f * static_cast<float>(sample + 1) / smoothingSamples;
    const auto expectedOutput =
        1.f + expectedDepth * referenceBuffer.getSample(0, sample);
    EXPECT_NEAR(testBuffer.getSample(0, sample), expectedOutput, 1e-5f);
  }
}
}  // namespace tremolo
