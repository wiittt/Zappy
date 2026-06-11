##
## EPITECH PROJECT, 2026
## main
## File description:
## the main
##

import sys
import socket

from macros import *
from parsing import *
from connection import *
from zappy_map import *

def game_loop(zappy_map, client_socket) -> int:
    return SUCCESS

def main() -> int:
    zappy_map: map_t | None = None
    client_socket: socket.socket | None = None
    parse: Parsing_t = parsing(sys.argv)

    if parse is None:
        print_help()
        return ERROR_ARG
    client_socket = handle_connection(parse.port, parse.name, parse.machine)
    if client_socket == CONNECTION_ERROR:
        return CONNECTION_ERROR
    zappy_map = init_map(client_socket)
    if zappy_map == CONNECTION_ERROR:
        return MAP_ERROR
    return game_loop(zappy_map, client_socket)

if __name__ == "__main__":
    sys.exit(main())
