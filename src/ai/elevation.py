##
## EPITECH PROJECT, 2026
## elevation
## File description:
## handle the trantorian elevation
##

import socket

from macros import *
from trantorian import *
from commands import start_incantation

ELEVATION_REQUIREMENTS = {
    1: {"linemate": 1},
    2: {"linemate": 1, "deraumere": 1, "sibur": 1},
    3: {"linemate": 2, "sibur": 1, "phiras": 2},
    4: {"linemate": 1, "deraumere": 1, "sibur": 2, "phiras": 1},
    5: {"linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3},
    6: {"linemate": 1, "deraumere": 2, "sibur": 3, "phiras": 1},
    7: {"linemate": 2, "deraumere": 2, "sibur": 2, "mendiane": 2, "phiras": 2, "thystame": 1}
}

def check_elevation(trantorian: trantorian_t) -> str | None:
    """check if the player can elevate, return the missing stone otherwise"""
    requirements: dict = []

    if trantorian is None or trantorian.level not in ELEVATION_REQUIREMENTS:
        return None
    requirements = ELEVATION_REQUIREMENTS[trantorian.level]
    for stone, needed in requirements.items():
        if trantorian.stones.stones_name.get(stone, 0) < needed:
            return stone
    return None

def missing_stone(trantorian: trantorian_t, tile_contents: list) -> str | None:
    """return True if the tile contains the stone needed for the next elevation"""
    needed: str | None = check_elevation(trantorian)

    if needed is None:
        return None
    return needed if needed in tile_contents else None

def handle_elevation(trantorian: trantorian_t, player_socket: socket.socket) -> trantorian_t:
    """increases the player's level if the conditions are met"""
    response: str = None

    if check_elevation(trantorian) is None:
        response = start_incantation(player_socket)
        if response.startswith("Elevation underway"):
            trantorian.level += 1
    return trantorian
