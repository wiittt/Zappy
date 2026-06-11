/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** tests for the server parsing
*/

#include "Parsing.hpp"
#include "Utils.hpp"
#include <criterion/criterion.h>
#include <getopt.h>

Test(ParsingServer, valid_arguments)
{
    optind = 1;
    char *argv[] = {
        (char *)"zappy_server",
        (char *)"-p", (char *)"4242",
        (char *)"-x", (char *)"10",
        (char *)"-y", (char *)"10",
        (char *)"-n", (char *)"TeamA", (char *)"TeamB",
        (char *)"-c", (char *)"2",
        (char *)"-f", (char *)"100"
    };
    int argc = sizeof(argv) / sizeof(argv[0]);

    Parsing parser;
    Server server = parser.parsingServer(argc, argv);

    cr_assert_eq(server.getPort(), 4242);
    cr_assert_eq(server.getWidth(), 10);
    cr_assert_eq(server.getHeight(), 10);
    cr_assert_eq(server.getClientsNb(), 2);
    cr_assert_eq(server.getFreq(), 100);
    cr_assert_eq(server.getTeamNames().size(), 2);
    cr_assert_str_eq(server.getTeamNames()[0].c_str(), "TeamA");
    cr_assert_str_eq(server.getTeamNames()[1].c_str(), "TeamB");
}

Test(ParsingServer, missing_required_argument_returns_empty_server)
{
    optind = 1;
    char *argv[] = {
        (char *)"zappy_server",
        (char *)"-p", (char *)"4242",
        (char *)"-x", (char *)"10",
        (char *)"-y", (char *)"10",
        (char *)"-n", (char *)"TeamA",
        (char *)"-c", (char *)"2"
        // manque -f
    };
    int argc = sizeof(argv) / sizeof(argv[0]);

    Parsing parser;
    Server server = parser.parsingServer(argc, argv);

    cr_assert_eq(server.getPort(), 0);
    cr_assert_eq(server.getWidth(), 0);
    cr_assert_eq(server.getHeight(), 0);
    cr_assert_eq(server.getClientsNb(), 0);
    cr_assert_eq(server.getFreq(), 0);
    cr_assert_eq(server.getTeamNames().size(), 0);
}

Test(ParsingServer, valid_team_names_parsing)
{
    optind = 1;
    char *argv[] = {
        (char *)"zappy_server",
        (char *)"-p", (char *)"4242",
        (char *)"-x", (char *)"10",
        (char *)"-y", (char *)"10",
        (char *)"-n", (char *)"TeamA", (char *)"TeamB",
        (char *)"-c", (char *)"2",
        (char *)"-f", (char *)"100"
    };
    int argc = sizeof(argv) / sizeof(argv[0]);

    Parsing parser;
    Server server = parser.parsingServer(argc, argv);

    cr_assert_eq(server.getTeamNames().size(), 2);
    cr_assert_str_eq(server.getTeamNames()[0].c_str(), "TeamA");
    cr_assert_str_eq(server.getTeamNames()[1].c_str(), "TeamB");
}
