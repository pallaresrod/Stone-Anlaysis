/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_arg_parser.cpp
*/

#include <criterion/criterion.h>
#include "../include/ArgParser.hpp"
#include "../include/Analyzer.hpp"
#include "../include/Cypher.hpp"
#include "../include/Decypher.hpp"
#include <memory>

using namespace stone;

Test(arg_parser, analyze_mode) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"-a", (char*)"input.wav", (char*)"5"};
    int argc = 4;
    
    auto result = parser.parse(argc, argv);
    cr_assert_not_null(result.get());
    Analyzer *analyzer = dynamic_cast<Analyzer*>(result.get());
    cr_assert_not_null(analyzer);
}

Test(arg_parser, cypher_mode) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"--cypher", (char*)"in.wav", (char*)"out.wav", (char*)"secret"};
    int argc = 5;
    
    auto result = parser.parse(argc, argv);
    cr_assert_not_null(result.get());
    Cypher *cypher = dynamic_cast<Cypher*>(result.get());
    cr_assert_not_null(cypher);
}

Test(arg_parser, decypher_mode) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"-d", (char*)"encoded.wav"};
    int argc = 3;
    
    auto result = parser.parse(argc, argv);
    cr_assert_not_null(result.get());
    Decypher *decypher = dynamic_cast<Decypher*>(result.get());
    cr_assert_not_null(decypher);
}

Test(arg_parser, help_mode) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"--help"};
    int argc = 2;
    
    auto result = parser.parse(argc, argv);
    cr_assert_null(result.get());
}

Test(arg_parser, no_args) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis"};
    int argc = 1;
    
    cr_assert_throw(parser.parse(argc, argv), std::runtime_error);
}

Test(arg_parser, invalid_mode) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"-x"};
    int argc = 2;
    
    cr_assert_throw(parser.parse(argc, argv), std::runtime_error);
}

Test(arg_parser, missing_args_analyze) {
    ArgParser parser;
    char *argv[] = {(char*)"./stone_analysis", (char*)"-a", (char*)"input.wav"};
    int argc = 3;
    
    cr_assert_throw(parser.parse(argc, argv), std::runtime_error);
}
