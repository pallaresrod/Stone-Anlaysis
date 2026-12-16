/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Cypher.cpp
*/

#include "../include/Cypher.hpp"
#include "../include/Wavfile.hpp"
#include "../include/ParseFrequency.hpp"
#include <iostream>
#include <cmath>
#include <vector>
#include <filesystem>
#include <stdexcept>

namespace stone {

Cypher::Cypher(const std::string& input_path, const std::string& output_path, const std::string& message)
    : _inputPath(input_path), _outputPath(output_path), _message(message) {}

int Cypher::execute() {
    try {
        ParseFrequency parser;

        // 1. Every character must be encodable (no silent substitution)
        for (char c : _message) {
            if (!parser.isSupported(c)) {
                throw std::runtime_error(std::string("Unsupported character '") + c +
                    "' in message (only letters, digits and space are allowed)");
            }
        }

        Wavfile wav(_inputPath);

        // 2. The message and its terminator must fit: one character per full chunk
        size_t total_samples = wav.getHeader().data_size / sizeof(int16_t);
        size_t capacity = total_samples / Wavfile::CHUNK_SIZE;
        size_t max_length = capacity > 0 ? capacity - 1 : 0;
        if (_message.size() > max_length) {
            throw std::runtime_error("Message too long: " + std::to_string(_message.size()) +
                " characters, but this file can hold at most " + std::to_string(max_length));
        }

        // 3. Writing to the input file would truncate it before it is read
        std::error_code ec;
        if (std::filesystem::exists(_outputPath, ec) &&
            std::filesystem::equivalent(_inputPath, _outputPath, ec)) {
            throw std::runtime_error("Output file must be different from the input file");
        }

        wav.openOutput(_outputPath);
        const double PI = std::acos(-1.0);

        const int16_t INJECTION_AMPLITUDE = 100;

        std::string full_message = _message + '\0';
        size_t message_index = 0;

        long long time = 0;

        while (!wav.isEOF()) {
            std::vector<int16_t> chunk = wav.readChunk();
            if (chunk.empty()) break;

            if (message_index < full_message.size()) {
                char current_char = full_message[message_index];
                double target_freq = parser.charToFreq(current_char);

                for (size_t i = 0; i < chunk.size(); ++i) {
                    double wave = std::sin(2.0 * PI * target_freq * time / 48000.0);

                    int32_t mixed = chunk[i] + static_cast<int32_t>(wave * INJECTION_AMPLITUDE);
                    if (mixed > 32767) mixed = 32767;
                    else if (mixed < -32768) mixed = -32768;

                    chunk[i] = static_cast<int16_t>(mixed);
                    time++;
                }
                message_index++;
            } else {
                time += chunk.size();
            }

            wav.writeChunk(chunk);
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}

} // stone