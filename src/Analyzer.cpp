/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Analyzer.cpp
*/

#include "../include/Analyzer.hpp"
#include "../include/Wavfile.hpp"
#include "../include/Fft.hpp"
#include <iostream>
#include <vector>
#include <complex>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <stdexcept>

namespace stone {

namespace {

struct Peak {
    double magnitude;
    double frequency;
};

// Interpolates the true peak position between FFT bins (Gaussian
// interpolation on log-magnitudes, very accurate with a Hann window).
// Returns the offset from the centre bin, in [-0.5, 0.5].
double interpolatePeak(double left, double centre, double right)
{
    const double eps = 1e-12;
    double l = std::log(left + eps);
    double c = std::log(centre + eps);
    double r = std::log(right + eps);
    double denom = l - 2.0 * c + r;

    if (std::abs(denom) < eps)
        return 0.0;
    return std::clamp(0.5 * (l - r) / denom, -0.5, 0.5);
}

} // namespace

Analyzer::Analyzer(const std::string &inFile, int n) : _inFile(inFile), _n(n)
{
    if (_n <= 0)
        throw std::invalid_argument("N must be a strictly positive integer");
}

int Analyzer::execute() {
    Wavfile wav(_inFile);
    std::vector<std::complex<double>> samples;

    while (!wav.isEOF()) {
        std::vector<int16_t> chunk = wav.readChunk();
        if (chunk.empty())
            break;
        for (int16_t sample : chunk) {
            samples.push_back({static_cast<double>(sample), 0.0});
        }
    }

    std::cout << "Top " << _n << " frequencies:" << std::endl;
    if (samples.size() < 3) {
        return 0;
    }

    // Hann window on the real samples (before the FFT pads to a power of 2):
    // reduces spectral leakage so that one tone does not spill into many bins.
    const double PI = std::acos(-1.0);
    const size_t n_samples = samples.size();
    for (size_t i = 0; i < n_samples; ++i) {
        double w = 0.5 * (1.0 - std::cos(2.0 * PI * i / (n_samples - 1)));
        samples[i] *= w;
    }

    FFT fft_processor;
    fft_processor.fft(samples, false);

    const size_t n_fft = samples.size();
    const double sampleRate = static_cast<double>(wav.getHeader().sample_rate);
    const double binWidth = sampleRate / static_cast<double>(n_fft);

    std::vector<double> mags(n_fft / 2 + 1);
    for (size_t i = 0; i < mags.size(); ++i) {
        mags[i] = fft_processor.getMagnitude(samples[i]);
    }

    // Keep only local maxima: each tone is reported once, not once per bin.
    // The DC bin (0 Hz) and the Nyquist bin are not frequencies of the sound.
    std::vector<Peak> peaks;
    for (size_t i = 1; i + 1 < mags.size(); ++i) {
        if (mags[i] > mags[i - 1] && mags[i] >= mags[i + 1] && mags[i] > 0.0) {
            double offset = interpolatePeak(mags[i - 1], mags[i], mags[i + 1]);
            peaks.push_back({mags[i], (static_cast<double>(i) + offset) * binWidth});
        }
    }

    // Strict weak ordering: descending magnitude, ties by ascending frequency.
    std::sort(peaks.begin(), peaks.end(), [](const Peak &a, const Peak &b) {
        if (a.magnitude != b.magnitude)
            return a.magnitude > b.magnitude;
        return a.frequency < b.frequency;
    });

    std::cout << std::fixed << std::setprecision(1);
    for (size_t i = 0; i < static_cast<size_t>(_n) && i < peaks.size(); ++i) {
        std::cout << peaks[i].frequency << " Hz" << std::endl;
    }

    return 0;
}

} // stone
