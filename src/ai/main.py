##
## EPITECH PROJECT, 2026
## main
## File description:
## the main
##

import sys
import socket
import random

import macros
from macros import *
from parsing import *
from zappy_map import *
from connection import *
from scout import Scout
from survivor import Survivor
from behavior import game_loop
from collector import Collector
from spartacus import Spartacus
from trantorian import trantorian_t

def main() -> int:
    """handle all of the ai logic, parse the arguments then start the ai behavior"""
    zappy_map: map_t | None = None
    client_socket: socket.socket | None = None
    parse: Parsing_t = parsing(sys.argv)
    trantorian: trantorian_t = trantorian_t()

    if parse is None:
        print_help()
        return ERROR_ARG
    client_socket = handle_connection(parse.port, parse.name, parse.machine)
    if client_socket == CONNECTION_ERROR:
        return CONNECTION_ERROR
    zappy_map = init_map(client_socket)
    if zappy_map == CONNECTION_ERROR:
        return MAP_ERROR
    strategy = random.choice([Collector, Scout, Survivor, Spartacus])()
    print(f"{bcolors.OKCYAN}Strategy choosed: {strategy.__class__.__name__}.{bcolors.ENDC}")
    game_loop(client_socket, strategy, trantorian)
    print(f"{bcolors.OKGREEN}Player: {macros.PLAYER_NUMBER}, died at level: {trantorian.level}.{bcolors.ENDC}")
    return SUCCESS

if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        if macros.SHOW_LOG:
            print(f"{bcolors.OKGREEN}Killed player {macros.PLAYER_NUMBER} at level {macros.PLAYER_LEVEL}{bcolors.ENDC}.")
        print(f"\n{bcolors.WARNING}ManuManual interrupt.{bcolors.ENDC}")
        sys.exit(0)
