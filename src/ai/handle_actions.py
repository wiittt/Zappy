##
## EPITECH PROJECT, 2026
## handle_action
## File description:
## every possible choices by the ai
##

import socket

from macros import *
from commands import *
from strategy import Strategy
from trantorian import trantorian_t
from elevation import missing_stone
from message import BROADCAST_RECEIVE

def move_to_tile(index: int, player_socket: socket.socket) -> None:
    """move the player toward a tile at a given index by computing its row and position"""
    if index == 0:
        return
    row: int = 0
    
    while (row + 1) ** 2 <= index:
        row += 1       
    center_of_row: int = row ** 2 + row    
    for _ in range(row):
        forward(player_socket)
    if index < center_of_row:
        left(player_socket)
        for _ in range(center_of_row - index):
            forward(player_socket)           
    elif index > center_of_row:
        right(player_socket)
        for _ in range(index - center_of_row):
            forward(player_socket)

def get_food(player_socket: socket.socket, tiles: tuple) -> bool:
    """search for food and move to the location"""
    for index, tile_contents in enumerate(tiles):
        if "food" in tile_contents:
            move_to_tile(index, player_socket)
            take_object(player_socket, "food")
            return True
    return False

def get_stone(player_socket: socket.socket, trantorian: trantorian_t, tiles: tuple) -> bool:
    """search for missing stones and move to the location"""
    for index, tile_contents in enumerate(tiles):
        stone = missing_stone(trantorian, tile_contents)
        if stone is not None:
            move_to_tile(index, player_socket)
            take_object(player_socket, stone)
            return True
    return False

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

def search_for_player(player_socket: socket.socket,
                      trantorian: trantorian_t, strategy: Strategy) -> bool:
    """Send it's level and see if other players of the same level are nearby.
    If so, move towards them to try to elevate."""
    broadcast_text(player_socket, f"level {trantorian.level}")
    for broadcast in BROADCAST_RECEIVE:
        if f"level {trantorian.level}" in broadcast["text"]:
            move_to_tile(broadcast["direction"], player_socket)
            BROADCAST_RECEIVE.clear()
            return True
        elif f"level {trantorian.level - 1}" in broadcast["text"]:
            move_to_tile(broadcast["direction"], player_socket)
            eject_player_from_this_tile(player_socket)
            return True
    BROADCAST_RECEIVE.clear()
    return False

def handle_look(player_socket: socket.socket) -> tuple:
    """send the look command and return a list of tiles, each tile being a list of objects on it"""
    result: list = []
    look: tuple = look_arround(player_socket).strip("[] \n").split(',')

    for entry in look:
        parts: list = entry.strip().split(' ')
        result.append(parts)
    return result
