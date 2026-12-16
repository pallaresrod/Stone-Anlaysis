/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** IStone.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_ISTONE_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_ISTONE_HPP

namespace stone {

class IStone {
public:
  virtual ~IStone() = default;
  virtual int execute() = 0;
};

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_ISTONE_HPP
