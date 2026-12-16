/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** Wavfile.cpp
*/

#include "../include/Wavfile.hpp"
#include <cstring>
#include <stdexcept>
#include <iostream>

namespace stone {

Wavfile::Wavfile(std::string filepath) : _filepath(filepath) {
    _in_file.open(filepath, std::ios::binary);
    if (!_in_file.is_open()) {
        throw std::runtime_error("Could not open input file: " + filepath);
    }
    _in_file.read(reinterpret_cast<char*>(&_header), sizeof(WavHeader));
    if (!_in_file) {
        throw std::runtime_error("File is too small or corrupted.");
    }

    validateHeader();
    _in_file.seekg(0, std::ios::end);
    std::streamsize actual_size = _in_file.tellg();
    _in_file.seekg(sizeof(WavHeader), std::ios::beg);

    if (actual_size < static_cast<std::streamsize>(sizeof(WavHeader) + _header.data_size)) {
        throw std::runtime_error("Error: File content is smaller than declared data_size.");
    }
}

Wavfile::~Wavfile() {
    if (_in_file.is_open()) _in_file.close();
    if (_out_file.is_open()) _out_file.close();
}

void Wavfile::validateHeader() {
    if (std::strncmp(_header.riff_magic, "RIFF", 4) != 0 || std::strncmp(_header.wave_magic, "WAVE", 4) != 0) {
        throw std::runtime_error("File is not a valid WAV format.");
    }
    if (_header.audio_format != 1)
        throw std::runtime_error("File must be uncompressed PCM.");
    if (_header.num_channels != 1)
        throw std::runtime_error("File must be Mono (1 channel).");
    if (_header.sample_rate != 48000)
        throw std::runtime_error("Sample rate must be exactly 48kHz.");
    if (_header.bits_per_sample != 16)
        throw std::runtime_error("File must be 16-bit.");
}

std::vector<int16_t> Wavfile::readChunk() {
    std::vector<int16_t> buffer(CHUNK_SIZE, 0);

    _in_file.read(reinterpret_cast<char*>(buffer.data()), CHUNK_SIZE *
        sizeof(int16_t));

    size_t bytesRead = _in_file.gcount();
    size_t samplesRead = bytesRead / sizeof(int16_t);

    buffer.resize(samplesRead);

    return buffer;
}

bool Wavfile::isEOF() const {
    return _in_file.eof();
}

void Wavfile::openOutput(const std::string &out_filepath) {
    _out_file.open(out_filepath, std::ios::binary);
    if (!_out_file.is_open()) {
        throw std::runtime_error("Could not create output file: " + out_filepath);
    }
    _out_file.write(reinterpret_cast<const char*>(&_header), sizeof
        (WavHeader));
}

void Wavfile::writeChunk(const std::vector<int16_t>& chunk) {
    if (!_out_file.is_open()) {
        throw std::runtime_error("Attempted to write without opening output file.");
    }
    _out_file.write(reinterpret_cast<const char*>(chunk.data()), chunk.size() * sizeof(int16_t));
}

WavHeader Wavfile::getHeader() const {
    return _header;
}

} // namespace stone
