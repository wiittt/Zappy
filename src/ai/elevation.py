##
## EPITECH PROJECT, 2026
## elevation
## File description:
## handle the trantorian elevation
##

import socket

import macros
from utils import *
from macros import *
from trantorian import *
from commands import start_incantation, set_object_down

ELEVATION_REQUIREMENTS = {
    1: {"linemate": 1},
    2: {"linemate": 1, "deraumere": 1, "sibur": 1},
    3: {"linemate": 2, "sibur": 1, "phiras": 2},
    4: {"linemate": 1, "deraumere": 1, "sibur": 2, "phiras": 1},
    5: {"linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3},
    6: {"linemate": 1, "deraumere": 2, "sibur": 3, "phiras": 1},
    7: {"linemate": 2, "deraumere": 2, "sibur": 2, "mendiane": 2, "phiras": 2, "thystame": 1}
}

PLAYERS_REQUIRED = {
    1: 1, 2: 2, 3: 2, 4: 4, 5: 4, 6: 6, 7: 6
}

def check_elevation(trantorian: trantorian_t) -> str | None:
    """check if the player has the required stones in inventory"""
    if trantorian is None or trantorian.level not in ELEVATION_REQUIREMENTS:
        return "max_level"  
    requirements = ELEVATION_REQUIREMENTS[trantorian.level]
    for stone, needed in requirements.items():
        if trantorian.stones.stones_name.get(stone, 0) < needed:
            return stone
    return None

def check_players_on_tile(level: int, current_tile: list) -> bool:
    """Check if there are enough players on the current tile for the elevation"""
    if level not in PLAYERS_REQUIRED:
        return False
    player_count = current_tile.count("player")
    return player_count >= PLAYERS_REQUIRED[level]

def missing_stone(trantorian: trantorian_t, tile_contents: list) -> str | None:
    """return True if the tile contains the stone needed for the next elevation"""
    needed: str | None = check_elevation(trantorian)

    if needed is None:
        return None
    if needed == "max_level":
        if macros.SHOW_LOG:
            print(f"{bcolors.OKBLUE}[INFO]: {bcolors.OKGREEN} Player {macros.PLAYER_NUMBER} reach max level.{bcolors.ENDC}")
        return None
    return needed if needed in tile_contents else None

def handle_elevation(trantorian: trantorian_t, player_socket: socket.socket) -> trantorian_t:
    """clean the tile, drop the stones and start the incantation"""
    requirements = ELEVATION_REQUIREMENTS.get(trantorian.level)

    if not requirements:
        return trantorian
    for stone, needed in requirements.items():
        for _ in range(needed):
            set_object_down(player_socket, stone)
            trantorian.stones.stones_name[stone] -= 1
    response = start_incantation(player_socket)        
    if response and "Current level:" in response:
        level_part = response.split("Current level:")[1]
        trantorian.level = int(''.join(filter(str.isdigit, level_part)))
        macros.PLAYER_LEVEL = trantorian.level   
        if macros.SHOW_LOG:
            print(f"{bcolors.OKBLUE}[INFO] {bcolors.OKGREEN}Elevation success, current level: {trantorian.level}.{bcolors.ENDC}")
    return trantorian
