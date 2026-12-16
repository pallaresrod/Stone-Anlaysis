/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_parse_frequency.cpp
*/

#include <criterion/criterion.h>
#include "../include/ParseFrequency.hpp"

using namespace stone;

Test(parse_frequency, char_to_freq) {
    ParseFrequency pf;
    cr_assert_float_eq(pf.charToFreq('a'), 18000.0, 1e-6);
    cr_assert_float_eq(pf.charToFreq('b'), 18100.0, 1e-6);
    cr_assert_float_eq(pf.charToFreq('0'), 20600.0, 1e-6);
    cr_assert_float_eq(pf.charToFreq(' '), 21600.0, 1e-6);
    // Case insensitive
    cr_assert_float_eq(pf.charToFreq('A'), 18000.0, 1e-6);
}

Test(parse_frequency, freq_to_char) {
    ParseFrequency pf;
    cr_assert_eq(pf.freqToChar(18000.0), 'a');
    cr_assert_eq(pf.freqToChar(18010.0), 'a'); // Close enough
    cr_assert_eq(pf.freqToChar(18060.0), 'b'); // Closer to b (18100) than a (18000)? 
    // 18100 - 18060 = 40. 18060 - 18000 = 60. So 'b'.
    cr_assert_eq(pf.freqToChar(21600.0), ' ');
    cr_assert_eq(pf.freqToChar(50.0), '\0'); // Far away
}

Test(parse_frequency, min_max_freq) {
    ParseFrequency pf;
    cr_assert_float_eq(pf.getMinFreq(), 18000.0, 1e-6);
    cr_assert_float_eq(pf.getMaxFreq(), 21700.0, 1e-6); // \0 is the last one at 21700
}
