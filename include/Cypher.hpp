/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Cypher.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_CYPHER_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_CYPHER_HPP

#include "IStone.hpp"
#include <string>

namespace stone {

    class Cypher : public IStone {
    public:
        Cypher(const std::string&input_path, const std::string&output_path, const std::string&message);
        ~Cypher() override = default;

        int execute() override;

    private:
        std::string _inputPath;
        std::string _outputPath;
        std::string _message;
    };

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_CYPHER_HPP
