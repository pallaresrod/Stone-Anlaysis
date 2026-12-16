/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** main.cpp
*/

#include <iostream>
#include <exception>
#include <memory>
#include "../include/ArgParser.hpp"
#include "../include/IStone.hpp"

int main(int argc, char **argv)
{
    stone::ArgParser parser;
    try {
        std::unique_ptr<stone::IStone> action = parser.parse(argc, argv);
        if (!action) {
            return 0;
        }
        return action->execute();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
}