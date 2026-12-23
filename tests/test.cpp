#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <vector>

#include <gtest/gtest.h>

#include "fft/fft_spectrum.h"

TEST(FFTSpectrum, FindsBinAlignedSinePeak) {
    constexpr int sampleCount = 256;
    constexpr double sampleRate = 256.0;
    constexpr double pi = 3.14159265358979323846;
    constexpr std::array sineFrequencies{13, 29};

    std::vector<double> samples(sampleCount);
    fft_spectrum spectrum(sampleCount);
    for (const int sineFrequency : sineFrequencies) {
        for (int i = 0; i < sampleCount; ++i) {
            const double time = static_cast<double>(i) / sampleRate;
            samples[i] = std::sin(2.0 * pi * sineFrequency * time);
        }

        spectrum.updateData(samples.data());

        const auto bins = spectrum.getSpectrum();
        ASSERT_EQ(bins.size(), sampleCount / 2 + 1);

        const auto peak = std::max_element(bins.begin(), bins.end(), [](const auto& lhs, const auto& rhs) {
            return lhs[1] < rhs[1];
        });
        ASSERT_NE(peak, bins.end());
        EXPECT_EQ(std::distance(bins.begin(), peak), sineFrequency);
        EXPECT_NEAR((*peak)[1], sampleCount / 2.0, 1e-4);
    }
}
