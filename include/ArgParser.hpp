/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** ArgParser.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_ARGPARSER_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_ARGPARSER_HPP

#include "IStone.hpp"
#include <memory>
#include <string>
#include <vector>

namespace stone {

class ArgParser {
public:
    ArgParser() = default;
    ~ArgParser() = default;

    std::unique_ptr<IStone> parse(int argc, char **argv);

    static void displayHelp();

private:
    std::unique_ptr<IStone> handleAnalyze(int argc, char **argv, int &index);
    std::unique_ptr<IStone> handleCypher(int argc, char **argv, int &index);
    std::unique_ptr<IStone> handleDecypher(int argc, char **argv, int &index);
};

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_ARGPARSER_HPP
