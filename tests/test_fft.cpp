/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_fft.cpp
*/

#include <criterion/criterion.h>
#include "../include/Fft.hpp"
#include <vector>
#include <complex>

using namespace stone;

Test(fft, simple_fft) {
    FFT fft_obj;
    std::vector<std::complex<double>> signal = {{1.0, 0.0}, {1.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}};
    fft_obj.fft(signal, false);

    cr_assert_eq(signal.size(), 4);
    // DC component: 1+1+0+0 = 2
    cr_assert_float_eq(signal[0].real(), 2.0, 1e-6);
    cr_assert_float_eq(signal[0].imag(), 0.0, 1e-6);
}

Test(fft, inverse_fft) {
    FFT fft_obj;
    std::vector<std::complex<double>> signal = {{1.0, 0.0}, {0.0, 0.0}, {1.0, 0.0}, {0.0, 0.0}};
    std::vector<std::complex<double>> original = signal;
    
    fft_obj.fft(signal, false);
    fft_obj.fft(signal, true);

    for (size_t i = 0; i < signal.size(); ++i) {
        cr_assert_float_eq(signal[i].real(), original[i].real(), 1e-6);
        cr_assert_float_eq(signal[i].imag(), original[i].imag(), 1e-6);
    }
}

Test(fft, magnitude) {
    FFT fft_obj;
    std::complex<double> c(3.0, 4.0);
    double mag = fft_obj.getMagnitude(c);
    cr_assert_float_eq(mag, 5.0, 1e-6);
}

Test(fft, resize_power_of_two) {
    FFT fft_obj;
    std::vector<std::complex<double>> signal = {{1.0, 0.0}, {1.0, 0.0}, {1.0, 0.0}};
    fft_obj.fft(signal, false);
    cr_assert_eq(signal.size(), 4);
}
