/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Fft.cpp
*/

#include "../include/Fft.hpp"


namespace stone {
    //https://cp-algorithms.com/algebra/fft.html
using Complex = std::complex<double>;
const double PI = std::acos(-1.0);

static int reversePos(int num, int log2_n) {
    int res = 0;
    for (int i = 0; i < log2_n; i++) {
        int remainder = num % 2;
        res = (res * 2) + remainder;
        num = num / 2;
    }
    return res;
}

void FFT::fft(std::vector<Complex>& a, bool invert) {
    int n = a.size();
    if (n == 0) return;

    int next_power_of_2 = 1;
    int log2_n = 0;
    while (next_power_of_2 < n) {
        next_power_of_2 *= 2;
        log2_n++;
    }

    if (next_power_of_2 != n) {
        a.resize(next_power_of_2, Complex(0.0, 0.0));
        n = next_power_of_2;
    } else {
        log2_n = 0;
        int temp = 1;
        while (temp < n) {
            temp *= 2;
            log2_n++;
        }
    }

    for (int i = 0; i < n; i++) {
        int rev = reversePos(i, log2_n);
        if (i < rev) {
            std::swap(a[i], a[rev]);
        }
    }

    for (int len = 2; len <= n; len *= 2) {
        double angle = 2 * PI / len * (invert ? -1 : 1);
        Complex wlen(std::cos(angle), std::sin(angle));

        for (int i = 0; i < n; i += len) {
            Complex w(1);
            for (int j = 0; j < len / 2; j++) {
                Complex u = a[i + j];
                Complex v = a[i + j + len / 2] * w;

                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;

                w *= wlen;
            }
        }
    }
    if (invert) {
        for (Complex& x : a) {
            x /= n;
        }
    }
}

    //(pythagoras)
double FFT::getMagnitude(const Complex& complex_num) {
    return std::abs(complex_num);
}

} // namespace stone