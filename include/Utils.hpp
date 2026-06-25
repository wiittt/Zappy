/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Utils
*/

#ifndef UTILS_HPP_
#define UTILS_HPP_
#include <iostream>

#define RESET_TXT   "\033[0m"
#define BLACK_TXT   "\033[30m"      /* Black */
#define RED_TXT     "\033[31m"      /* Red */
#define GREEN_TXT   "\033[32m"      /* Green */
#define YELLOW_TXT  "\033[33m"      /* Yellow */
#define BLUE_TXT    "\033[34m"      /* Blue */
#define MAGENTA_TXT "\033[35m"      /* Magenta */
#define CYAN_TXT    "\033[36m"      /* Cyan */
#define WHITE_TXT   "\033[37m"      /* White */
#define BOLDBLACK_TXT   "\033[1m\033[30m"      /* Bold Black */
#define BOLDRED_TXT     "\033[1m\033[31m"      /* Bold Red */
#define BOLDGREEN_TXT   "\033[1m\033[32m"      /* Bold Green */
#define BOLDYELLOW_TXT  "\033[1m\033[33m"      /* Bold Yellow */
#define BOLDBLUE_TXT    "\033[1m\033[34m"      /* Bold Blue */
#define BOLDMAGENTA_TXT "\033[1m\033[35m"      /* Bold Magenta */
#define BOLDCYAN_TXT    "\033[1m\033[36m"      /* Bold Cyan */
#define BOLDWHITE_TXT   "\033[1m\033[37m"      /* Bold White */

class Utils {
    public:
        Utils() = default;
        ~Utils() = default;

        int helpServer(void);
        int helpAi(void);
        int helpGui(void);
};

#endif /* !UTILS_HPP_ */
