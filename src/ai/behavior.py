##
## EPITECH PROJECT, 2026
## behavior
## File description:
## handle the behavior of the player
##

import socket 
import random

from macros import *
from commands import *
from zappy_map import *
from message import BROADCAST_RECEIVE
from elevation import trantorian_t, handle_elevation, missing_stone

def get_inventory(trantorian: trantorian_t, player_socket: socket.socket) -> trantorian_t:
    """parse the server inventory response and update the trantorian's food and stones"""
    count: int = 0
    name: str = None
    client_inventory: list = inventory(player_socket).strip("[] \n").split(',')

    if len(client_inventory) != INVENTORY_SIZE:
        return
    for entry in client_inventory:
        parts: list = entry.strip().split(' ')
        if len(parts) != 2:
            return
        name = parts[0]
        count = int(parts[1])
        if name == "food":
            trantorian.food = count
        elif name in trantorian.stones.stones_name:
            trantorian.stones.stones_name[name] = count
    return trantorian

def handle_look(player_socket: socket.socket) -> tuple:
    """send the look command and return a list of tiles, each tile being a list of objects on it"""
    result: list = []
    look: tuple = look_arround(player_socket).strip("[] \n").split(',')

    for entry in look:
        parts: list = entry.strip().split(' ')
        result.append(parts)
    return result

def move_to_tile(index: int, player_socket: socket.socket) -> None:
    """move the player toward a tile at a given index by computing its row and position"""
    row: int = 0
    center_of_row: int = 0

    while (row + 1) ** 2 <= index:
        row += 1
    center_of_row = row ** 2 + row
    if index < center_of_row:
        left(player_socket)
        forward(player_socket)
    if index > center_of_row:
        right(player_socket)
        forward(player_socket)
    if index == center_of_row:
        forward(player_socket)

def search_for_player(player_socket: socket.socket, trantorian: trantorian_t) -> bool:
    """Send it's level and see if other players of the same level are nearby. If so, move towards them to try to elevate."""
    broadcast_text(player_socket, f"level {trantorian.level}")
    for broadcast in BROADCAST_RECEIVE:
        if f"level {trantorian.level}" in broadcast["text"]:
            move_to_tile(broadcast["direction"], player_socket)
            BROADCAST_RECEIVE.clear()
            return True
    BROADCAST_RECEIVE.clear()
    return False

def find_ressources(trantorian: trantorian_t, tiles: tuple, player_socket: socket.socket) -> None:
    """move toward food if running low, otherwise move toward the next needed stone"""
    stone: str = None

    if trantorian.food <= NEED_FOOD:
        for index, tile_contents in enumerate(tiles):
            if "food" in tile_contents:
                move_to_tile(index, player_socket)
                take_object(player_socket, "food")
                return
        random.choice([forward, left, right])(player_socket)
    else:
        for index, tile_contents in enumerate(tiles):
            stone = missing_stone(trantorian, tile_contents)
            if stone is not None:
                move_to_tile(index, player_socket)
                take_object(player_socket, stone)
                return
        if search_for_player(player_socket, trantorian):
            return
        random.choice([forward, left, right])(player_socket)

def game_loop(player_socket: socket.socket) -> int:
    """main loop: continuously update inventory, look around, find resources and attempt elevation"""
    look: list = []
    result: trantorian_t = None
    trantorian: trantorian_t = trantorian_t()

    while 1:
        result = get_inventory(trantorian, player_socket)
        if result is not None:
            trantorian = result
        if number_of_teams_unused_slots(player_socket) == 0:
            fork_a_player(player_socket)
        look = handle_look(player_socket)
        find_ressources(trantorian, look, player_socket)
        trantorian = handle_elevation(trantorian, player_socket)
    return SUCCESS
