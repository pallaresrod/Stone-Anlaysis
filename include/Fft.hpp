/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Fft.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_FFT_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_FFT_HPP
#include <complex>
#include <vector>
#include <cmath>
#include <algorithm>
namespace stone {

class FFT {
public:
    void fft(std::vector<std::complex<double>>& a, bool invert);
    double getMagnitude(const std::complex<double>& complex_num);
};

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_FFT_HPP
