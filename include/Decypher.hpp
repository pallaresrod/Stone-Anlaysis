/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** Decypher.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_DECYPHER_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_DECYPHER_HPP

#include "IStone.hpp"
#include <string>

namespace stone {

    class Decypher : public IStone {
    public:
        Decypher(std::string input_path);
        ~Decypher() override = default;

        int execute() override;

    private:
        std::string _inputPath;
    };

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_DECYPHER_HPP
