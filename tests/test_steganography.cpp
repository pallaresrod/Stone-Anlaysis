/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_steganography.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/Cypher.hpp"
#include "../include/Decypher.hpp"
#include "../include/Wavfile.hpp"
#include <fstream>
#include <cstdio>
#include <vector>
#include <cstring>

using namespace stone;

void redirect_all_stdout(void);

static void create_long_dummy_wav(const char* filename, size_t num_chunks) {
    WavHeader header;
    std::memcpy(header.riff_magic, "RIFF", 4);
    header.file_size = 36 + num_chunks * 4096 * 2;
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
    header.data_size = static_cast<uint32_t>(num_chunks * 4096 * 2);

    std::ofstream ofs(filename, std::ios::binary);
    ofs.write(reinterpret_cast<char*>(&header), sizeof(WavHeader));
    std::vector<int16_t> dummy_data(4096, 0);
    for (size_t i = 0; i < num_chunks; ++i) {
        ofs.write(reinterpret_cast<char*>(dummy_data.data()), dummy_data.size() * sizeof(int16_t));
    }
    ofs.close();
}

Test(steganography, full_cycle, .init = redirect_all_stdout) {
    const char* in_wav = "in_stego.wav";
    const char* out_wav = "out_stego.wav";
    std::string message = "hello";

    create_long_dummy_wav(in_wav, message.size() + 2); // message + \0 + buffer

    Cypher cypher(in_wav, out_wav, message);
    int ret_c = cypher.execute();
    cr_assert_eq(ret_c, 0);

    Decypher decypher(out_wav);
    int ret_d = decypher.execute();
    cr_assert_eq(ret_d, 0);

    cr_assert_stdout_eq_str("HELLO\n");

    std::remove(in_wav);
    std::remove(out_wav);
}

static bool file_exists(const char* filename) {
    std::ifstream f(filename);
    return f.good();
}

Test(steganography, uppercase_message_decodes_uppercase, .init = redirect_all_stdout) {
    const char* in_wav = "in_upper.wav";
    const char* out_wav = "out_upper.wav";

    create_long_dummy_wav(in_wav, 7);
    cr_assert_eq(Cypher(in_wav, out_wav, "Miaou").execute(), 0);
    cr_assert_eq(Decypher(out_wav).execute(), 0);
    cr_assert_stdout_eq_str("MIAOU\n");

    std::remove(in_wav);
    std::remove(out_wav);
}

Test(steganography, message_too_long, .init = cr_redirect_stderr) {
    const char* in_wav = "in_short.wav";
    const char* out_wav = "out_short.wav";

    std::remove(out_wav);
    create_long_dummy_wav(in_wav, 3); // room for 2 characters + terminator
    cr_assert_eq(Cypher(in_wav, out_wav, "abc").execute(), 84);
    cr_assert_not(file_exists(out_wav), "no output must be created on error");
    cr_assert_eq(Cypher(in_wav, out_wav, "ab").execute(), 0);

    std::remove(in_wav);
    std::remove(out_wav);
}

Test(steganography, unsupported_character, .init = cr_redirect_stderr) {
    const char* in_wav = "in_unsupported.wav";
    const char* out_wav = "out_unsupported.wav";

    std::remove(out_wav);
    create_long_dummy_wav(in_wav, 10);
    cr_assert_eq(Cypher(in_wav, out_wav, "hi!").execute(), 84);
    cr_assert_not(file_exists(out_wav), "no output must be created on error");

    std::remove(in_wav);
}

Test(steganography, same_input_and_output, .init = cr_redirect_stderr) {
    const char* wav = "in_same.wav";

    create_long_dummy_wav(wav, 5);
    std::ifstream before(wav, std::ios::binary | std::ios::ate);
    std::streamsize size_before = before.tellg();
    before.close();

    cr_assert_eq(Cypher(wav, wav, "abc").execute(), 84);

    std::ifstream after(wav, std::ios::binary | std::ios::ate);
    cr_assert_eq(after.tellg(), size_before, "input file must be left untouched");
    after.close();

    std::remove(wav);
}
