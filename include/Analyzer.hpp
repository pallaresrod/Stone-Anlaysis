/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Analyzer.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_ANALYZER_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_ANALYZER_HPP

#include "IStone.hpp"
#include <string>

namespace stone {

class Analyzer : public IStone {
public:
    Analyzer(const std::string &inFile, int n);
    ~Analyzer() override = default;

    int execute() override;

private:
    std::string _inFile;
    int _n;
};

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_ANALYZER_HPP
