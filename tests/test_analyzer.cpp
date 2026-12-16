/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_analyzer.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/Analyzer.hpp"
#include "../include/Wavfile.hpp"
#include <fstream>
#include <cstdio>
#include <vector>
#include <cmath>
#include <cstring>

using namespace stone;

void redirect_all_stdout(void);

Test(analyzer, simple_analyze, .init = redirect_all_stdout) {
    const char* filename = "test_analyze.wav";
    const double PI = std::acos(-1.0);
    // Create wav with 440 Hz (A4)
    WavHeader header;
    std::memcpy(header.riff_magic, "RIFF", 4);
    header.file_size = 36 + 4096 * 2;
    std::memcpy(header.wave_magic, "WAVE", 4);
    std::memcpy(header.fmt_magic, "fmt ", 4);
    header.fmt_size = 16;
    header.audio_format = 1;
    header.num_channels = 1;
    header.sample_rate = 48000;
    header.byte_rate = 48000 * 2;
    header.block_align = 2;
    header.bits_per_sample = 16;
    std::memcpy(header.data_magic, "data", 4);
    header.data_size = 4096 * 2;

    std::ofstream ofs(filename, std::ios::binary);
    ofs.write(reinterpret_cast<char*>(&header), sizeof(WavHeader));
    std::vector<int16_t> data(4096);
    for (int i = 0; i < 4096; ++i) {
        data[i] = static_cast<int16_t>(10000 * std::sin(2.0 * PI * 375.0 * i / 48000.0));
    }
    ofs.write(reinterpret_cast<char*>(data.data()), data.size() * sizeof(int16_t));
    ofs.close();

    Analyzer analyzer(filename, 1);
    analyzer.execute();

    cr_assert_stdout_eq_str("Top 1 frequencies:\n375.0 Hz\n");

    std::remove(filename);
}
