/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** ParseFrequency.hpp
*/
#ifndef G_CNA_400_BAR_4_1_STONEANALYSIS_1_PARSEFREQUENCY_HPP
#define G_CNA_400_BAR_4_1_STONEANALYSIS_1_PARSEFREQUENCY_HPP
#include <map>
namespace stone {

    class ParseFrequency {
    public:
        ParseFrequency();
        ~ParseFrequency() = default;

        double charToFreq(char c) const;
        char freqToChar(double freq) const;
        // True for letters (any case), digits and space
        bool isSupported(char c) const;

        double getMinFreq() const;
        double getMaxFreq() const;
        double getStep() const;

        // Spacing between two consecutive characters (Hz)
        static constexpr double STEP = 100.0;

    private:
        void buildMap();

        std::map<char, double> _FreqMap;
        std::map<double, char> _CharMap;

        double _minFreq;
        double _maxFreq;
    };

} // namespace stone

#endif // G_CNA_400_BAR_4_1_STONEANALYSIS_1_PARSEFREQUENCY_HPP
