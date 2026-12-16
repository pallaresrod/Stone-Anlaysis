/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** ParseFrequency.cpp
*/

#include "../include/ParseFrequency.hpp"
#include <cmath>
#include <cctype>

namespace stone {

ParseFrequency::ParseFrequency() {
    buildMap();
}

void ParseFrequency::buildMap() {
    double start_freq = 18000.0;
    const double step = STEP;

    _minFreq = start_freq;

    for (char c = 'a'; c <= 'z'; ++c) {
        _FreqMap[c] = start_freq;
        _CharMap[start_freq] = c;
        start_freq += step;
    }

    for (char c = '0'; c <= '9'; ++c) {
        _FreqMap[c] = start_freq;
        _CharMap[start_freq] = c;
        start_freq += step;
    }

    _FreqMap[' '] = start_freq;
    _CharMap[start_freq] = ' ';
    start_freq += step;

    _FreqMap['\0'] = start_freq;
    _CharMap[start_freq] = '\0';

    _maxFreq = start_freq;
}

// Case-insensitive: 'A' and 'a' share the same frequency.
double ParseFrequency::charToFreq(char c) const {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    auto it = _FreqMap.find(c);
    if (it != _FreqMap.end()) {
        return it->second;
    }
    return _FreqMap.at(' ');
}

char ParseFrequency::freqToChar(double freq) const {
    char best_char = '\0';
    double min_diff = 999999.0;

    for (const auto& pair : _CharMap) {
        double diff = std::abs(pair.first - freq);
        if (diff < min_diff) {
            min_diff = diff;
            best_char = pair.second;
        }
    }
    if (min_diff > STEP / 2.0) {
        return '\0';
    }
    return best_char;
}

bool ParseFrequency::isSupported(char c) const {
    if (c == '\0')
        return false;
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return _FreqMap.count(c) != 0;
}

double ParseFrequency::getMinFreq() const {
    return _minFreq;
}

double ParseFrequency::getMaxFreq() const {
    return _maxFreq;
}

double ParseFrequency::getStep() const {
    return STEP;
}

} // namespace stone