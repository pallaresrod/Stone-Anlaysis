/*
** EPITECH PROJECT, 2026
** Stone Analysis
** File description:
** test_redirect.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

void redirect_all_stdout(void) {
    cr_redirect_stdout();
    cr_redirect_stderr();
}
