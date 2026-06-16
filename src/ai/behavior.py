##
## EPITECH PROJECT, 2026
## behavior
## File description:
## handle the behavior of the player
##

import socket 

from macros import *
from commands import *
from zappy_map import *
from message import BROADCAST_RECEIVE
from elevation import trantorian_t, handle_elevation, missing_stone

def get_inventory(trantorian: trantorian_t, player_socket: socket.socket) -> trantorian_t:
    """parse the server inventory response and update the trantorian's food and stones"""
    client_inventory: list = inventory(player_socket).strip("[] \n").split(',')

    if len(client_inventory) != 7:
        return
    for entry in client_inventory:
        parts: list = entry.strip().split(' ')
        if len(parts) != 2:
            return
        name: str = parts[0]
        count: int = int(parts[1])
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
    row:int = 0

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

def search_for_player(player_socket: socket.socket, tiles: tuple, trantorian: trantorian_t) -> bool:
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
    if trantorian.food <= 10:
        for index, tile_contents in enumerate(tiles):
            if "food" in tile_contents:
                move_to_tile(index, player_socket)
                take_object(player_socket, "food")
                return
        forward(player_socket)
    else:
        for index, tile_contents in enumerate(tiles):
            stone = missing_stone(trantorian, tile_contents)
            if stone is not None:
                move_to_tile(index, player_socket)
                take_object(player_socket, stone)
                return
        if search_for_player(player_socket, tiles, trantorian):
            return
        forward(player_socket)

def game_loop(player_socket: socket.socket) -> int:
    """main loop: continuously update inventory, look around, find resources and attempt elevation"""
    trantorian: trantorian_t = trantorian_t()

    look: tuple
    while 1:
        result: trantorian_t = get_inventory(trantorian, player_socket)
        if result is not None:
            trantorian = result
        if number_of_teams_unused_slots(player_socket) == 0:
            fork_a_player(player_socket)
        look: list = handle_look(player_socket)
        find_ressources(trantorian, look, player_socket)
        trantorian = handle_elevation(trantorian, player_socket)
    return SUCCESS
