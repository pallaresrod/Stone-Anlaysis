/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_wavfile.cpp
*/

#include <criterion/criterion.h>
#include "../include/Wavfile.hpp"
#include <fstream>
#include <cstdio>
#include <cstring>

using namespace stone;

static void create_dummy_wav(const char* filename, uint16_t channels, uint32_t sample_rate, uint16_t bits) {
    WavHeader header;
    std::memcpy(header.riff_magic, "RIFF", 4);
    header.file_size = 36 + 1024;
    std::memcpy(header.wave_magic, "WAVE", 4);
    std::memcpy(header.fmt_magic, "fmt ", 4);
    header.fmt_size = 16;
    header.audio_format = 1;
    header.num_channels = channels;
    header.sample_rate = sample_rate;
    header.byte_rate = sample_rate * channels * (bits / 8);
    header.block_align = channels * (bits / 8);
    header.bits_per_sample = bits;
    std::memcpy(header.data_magic, "data", 4);
    header.data_size = 1024;

    std::ofstream ofs(filename, std::ios::binary);
    ofs.write(reinterpret_cast<char*>(&header), sizeof(WavHeader));
    std::vector<int16_t> dummy_data(512, 0);
    ofs.write(reinterpret_cast<char*>(dummy_data.data()), dummy_data.size() * sizeof(int16_t));
    ofs.close();
}

Test(wavfile, valid_header) {
    const char* filename = "test_valid.wav";
    create_dummy_wav(filename, 1, 48000, 16);

    try {
        Wavfile wav(filename);
        WavHeader read_header = wav.getHeader();
        cr_assert_eq(read_header.sample_rate, 48000);
        cr_assert_eq(read_header.num_channels, 1);
        cr_assert_eq(read_header.bits_per_sample, 16);
    } catch (const std::exception& e) {
        cr_assert(0, "Wavfile constructor failed: %s", e.what());
    }
    std::remove(filename);
}

Test(wavfile, invalid_sample_rate) {
    const char* filename = "test_invalid_sr.wav";
    create_dummy_wav(filename, 1, 44100, 16);

    cr_assert_throw(Wavfile wav(filename), std::runtime_error);
    std::remove(filename);
}

Test(wavfile, invalid_channels) {
    const char* filename = "test_invalid_chan.wav";
    create_dummy_wav(filename, 2, 48000, 16);

    cr_assert_throw(Wavfile wav(filename), std::runtime_error);
    std::remove(filename);
}

Test(wavfile, read_chunk) {
    const char* filename = "test_read.wav";
    create_dummy_wav(filename, 1, 48000, 16);

    Wavfile wav(filename);
    auto chunk = wav.readChunk();
    cr_assert_neq(chunk.size(), 0);
    
    std::remove(filename);
}
