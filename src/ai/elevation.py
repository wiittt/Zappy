##
## EPITECH PROJECT, 2026
## elevation
## File description:
## handle the trantorian elevation
##

import socket

from commands import inventory, start_incantation
from macros import *

ELEVATION_REQUIREMENTS = {
    1: {"linemate": 1},
    2: {"linemate": 1, "deraumere": 1, "sibur": 1},
    3: {"linemate": 2, "sibur": 1, "phiras": 2},
    4: {"linemate": 1, "deraumere": 1, "sibur": 2, "phiras": 1},
    5: {"linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3},
    6: {"linemate": 1, "deraumere": 2, "sibur": 3, "phiras": 1},
    7: {"linemate": 2, "deraumere": 2, "sibur": 2, "mendiane": 2, "phiras": 2, "thystame": 1}
}

class stones_t:
    def __init__(self):
        self.stones_name = {
            "linemate": 0,
            "deraumere": 0,
            "sibur": 0,
            "mendiane": 0,
            "phiras": 0,
            "thystame": 0
        }

class trantorian_t:
    """player infos, it's food, current level and number of stones"""
    def __init__(self):
        self.food = 0
        self.level = 1
        self.stones = stones_t()

def check_elevation(trantorian: trantorian_t) -> str | None:
    """check if the player can elevate, return the missing stone otherwise"""
    if trantorian is None or trantorian.level not in ELEVATION_REQUIREMENTS:
        return None
    requirements: dict = ELEVATION_REQUIREMENTS[trantorian.level]
    for stone, needed in requirements.items():
        if trantorian.stones.stones_name.get(stone, 0) < needed:
            return stone
    return None

def handle_elevation(trantorian: trantorian_t, client_socket: socket.socket) -> trantorian_t:
    """increases the player's level if the conditions are met"""
    if check_elevation(trantorian) is None:
        response: str = start_incantation(client_socket)
        if response.startswith("Elevation underway"):
            trantorian.level += 1
    return trantorian
