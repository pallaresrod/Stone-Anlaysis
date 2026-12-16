/*
** EPITECH PROJECT, 2026
** G-CNA-400-BAR-4-1-stoneanalysis-1
** File description:
** ArgParser.cpp
*/
#include "ArgParser.hpp"
#include "Analyzer.hpp"
#include "Cypher.hpp"
#include "Decypher.hpp"
#include <getopt.h>
#include <iostream>
#include <stdexcept>

namespace stone {

void ArgParser::displayHelp() {
    std::cout << "USAGE" << std::endl;
    std::cout << "    ./stone_analysis [--analyze | -a] IN_FILE N" << std::endl;
    std::cout << "                     [--cypher | -c] IN_FILE OUT_FILE MESSAGE" << std::endl;
    std::cout << "                     [--decypher | -d] IN_FILE" << std::endl << std::endl;
    std::cout << "DESCRIPTION" << std::endl;
    std::cout << "    IN_FILE     An audio file to be analyzed" << std::endl;
    std::cout << "    OUT_FILE    Output audio file of the cypher mode" << std::endl;
    std::cout << "    MESSAGE     The message to hide in the audio file" << std::endl;
    std::cout << "    N           Number of top frequencies to display" << std::endl;
}

std::unique_ptr<IStone> ArgParser::parse(int argc, char **argv) {
    if (argc == 1) {
        displayHelp();
        throw std::runtime_error("No arguments provided");
    }

    std::string arg = argv[1];
    if (arg != "-a" && arg != "--analyze" &&
        arg != "-c" && arg != "--cypher" &&
        arg != "-d" && arg != "--decypher" &&
        arg != "-h" && arg != "--help") {
        displayHelp();
        throw std::runtime_error("Invalid argument");
    }

    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"analyze", no_argument, 0, 'a'},
        {"cypher", no_argument, 0, 'c'},
        {"decypher", no_argument, 0, 'd'},
        {0, 0, 0, 0}
    };

    int option_index = 0;
    optind = 1;
    opterr = 0;

    int c = getopt_long(argc, argv, "hacd", long_options, &option_index);

    switch (c) {
        case 'h':
            displayHelp();
            return nullptr;
        case 'a':
            return handleAnalyze(argc, argv, optind);
        case 'c':
            return handleCypher(argc, argv, optind);
        case 'd':
            return handleDecypher(argc, argv, optind);
        default:
            displayHelp();
            throw std::runtime_error("Invalid or missing mode");
    }
}

std::unique_ptr<IStone> ArgParser::handleAnalyze(int argc, char **argv, int &index) {
    if (argc - index < 2) {
        displayHelp();
        throw std::runtime_error("Analyze mode requires IN_FILE and N");
    }
    std::string inFile = argv[index++];
    int n;
    try {
        std::string nStr = argv[index++];
        size_t pos = 0;
        n = std::stoi(nStr, &pos);
        if (pos != nStr.size() || n <= 0)
            throw std::invalid_argument("N");
    } catch (...) {
        displayHelp();
        throw std::runtime_error("N must be a strictly positive integer");
    }
    if (index < argc) {
        displayHelp();
        throw std::runtime_error("Too many arguments for analyze mode");
    }
    return std::make_unique<Analyzer>(inFile, n);
}

std::unique_ptr<IStone> ArgParser::handleCypher(int argc, char **argv, int &index) {
    if (argc - index < 3) {
        displayHelp();
        throw std::runtime_error("Cypher mode requires IN_FILE, OUT_FILE and MESSAGE");
    }
    std::string inFile = argv[index++];
    std::string outFile = argv[index++];
    std::string message = argv[index++];
    if (index < argc) {
        displayHelp();
        throw std::runtime_error("Too many arguments for cypher mode");
    }
    return std::make_unique<Cypher>(inFile, outFile, message);
}

std::unique_ptr<IStone> ArgParser::handleDecypher(int argc, char **argv, int &index) {
    if (argc - index < 1) {
        displayHelp();
        throw std::runtime_error("Decypher mode requires IN_FILE");
    }
    std::string inFile = argv[index++];
    if (index < argc) {
        displayHelp();
        throw std::runtime_error("Too many arguments for decypher mode");
    }
    return std::make_unique<Decypher>(inFile);
}

} // stone