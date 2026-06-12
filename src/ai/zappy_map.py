##
## EPITECH PROJECT, 2026
## zappy_map
## File description:
## handle the initialisation of the map and it's handling
##

import socket

from macros import *
from message import receive_message
class map_t:
    """stock the map infos"""
    def __init__(self, map_X: int, map_Y: int):
        self.map_X = map_X
        self.map_Y = map_Y


def init_map(client_socket: socket.socket) -> map_t:
    """fill the map class"""
    full_map: str = receive_message(client_socket)

    parts: tuple = full_map.split()
    if len(parts) != 2 or not parts[0].isnumeric() or not parts[1].isnumeric():
        return CONNECTION_ERROR
    return map_t(int(parts[0]), int(parts[1]))
