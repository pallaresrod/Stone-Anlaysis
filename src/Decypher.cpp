/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Decypher.cpp
*/

#include "../include/Decypher.hpp"
#include "../include/Wavfile.hpp"
#include "../include/ParseFrequency.hpp"
#include "../include/Fft.hpp"
#include <iostream>
#include <vector>
#include <complex>
#include <cctype>

namespace stone {

Decypher::Decypher(std::string input_path) : _inputPath(input_path) {}

int Decypher::execute() {
    try {
        Wavfile wav(_inputPath);
        ParseFrequency parser;

        const double SAMPLE_RATE = 48000.0;
        std::string extracted_message = "";

        while (!wav.isEOF()) {
            std::vector<int16_t> chunk = wav.readChunk();
            if (chunk.empty()) break;

            std::vector<std::complex<double>> complex_chunk(chunk.size());
            for (size_t i = 0; i < chunk.size(); ++i) {
                complex_chunk[i] = std::complex<double>(chunk[i], 0.0);
            }

            FFT fft_magic;
            fft_magic.fft(complex_chunk, false);

            double best_magnitude = 0.0;
            int best_index = -1;

            // https://www.sciencedirect.com/topics/engineering/nyquist-limit
            size_t half_size = complex_chunk.size() / 2;

            for (size_t i = 0; i < half_size; ++i) {
                double current_freq = (i * SAMPLE_RATE) / complex_chunk.size();

                double margin = parser.getStep() / 2.0;
                if (current_freq >= parser.getMinFreq() - margin && current_freq <= parser.getMaxFreq() + margin) {
                    double magnitude = fft_magic.getMagnitude(complex_chunk[i]);

                    if (magnitude > best_magnitude) {
                        best_magnitude = magnitude;
                        best_index = i;
                    }
                }
            }

            if (best_index != -1 && best_magnitude > 10000.0) {
                double peak_freq = (best_index * SAMPLE_RATE) / complex_chunk.size();
                char decoded_char = parser.freqToChar(peak_freq);
                if (decoded_char == '\0') {
                    break;
                }
                // Encoding is case-insensitive: output in uppercase like the subject
                extracted_message += static_cast<char>(std::toupper(static_cast<unsigned char>(decoded_char)));
            }
        }
        std::cout << extracted_message << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}

} // stone