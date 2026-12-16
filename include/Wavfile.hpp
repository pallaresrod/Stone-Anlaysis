/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Wavfile.hpp
*/

#ifndef WAVFILE_HPP
#define WAVFILE_HPP
#include <string>
#include <vector>
#include <cstdint>
#include <fstream>
namespace stone {
    //https://stackoverflow.com/questions/13660777/c-reading-the-data-part-of-a-wav-file
    #pragma pack(push, 1)
    struct WavHeader {
        char     riff_magic[4];
        uint32_t file_size;
        char     wave_magic[4];
        char     fmt_magic[4];
        uint32_t fmt_size;
        uint16_t audio_format;
        uint16_t num_channels;
        uint32_t sample_rate;
        uint32_t byte_rate;
        uint16_t block_align;
        uint16_t bits_per_sample;
        char     data_magic[4];
        uint32_t data_size;
    };
    #pragma pack(pop)

    class Wavfile {
    public:
        static const size_t CHUNK_SIZE = 4096;

        Wavfile(std::string filepath);
        ~Wavfile();

        std::vector<int16_t> readChunk();
        bool isEOF() const;

        void openOutput(const std::string&out_filepath);
        void writeChunk(const std::vector<int16_t>& chunk);

        WavHeader getHeader() const;

    private:
        void validateHeader();

        std::ifstream _in_file;
        std::ofstream _out_file;
        WavHeader _header;
        std::string _filepath;
    };
}
#endif