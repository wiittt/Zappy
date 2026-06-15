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
from elevation import trantorian_t, handle_elevation, check_elevation

def get_inventory(trantorian: trantorian_t, client_socket: socket.socket) -> trantorian_t:
    """parse the server inventory response and update the trantorian's food and stones"""
    client_inventory: list = inventory(client_socket).strip("[] \n").split(',')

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

def handle_look(client_socket: socket.socket) -> tuple:
    """send the look command and return a list of tiles, each tile being a list of objects on it"""
    result: list = []
    look: tuple = look_arround(client_socket).strip("[] \n").split(',')

    for entry in look:
        parts: list = entry.strip().split(' ')
        result.append(parts)
    return result

def move_to_tile(index: int, client_socket: socket.socket) -> None:
    """move the player toward a tile at a given index by computing its row and position"""
    row:int = 0

    while (row + 1) ** 2 <= index:
        row += 1
    center_of_row = row ** 2 + row
    if index < center_of_row:
        left(client_socket)
        forward(client_socket)
    if index > center_of_row:
        right(client_socket)
        forward(client_socket)
    if index == center_of_row:
        forward(client_socket)

def missing_stone(trantorian: trantorian_t, tile_contents: list) -> str | None:
    """return True if the tile contains the stone needed for the next elevation"""
    needed: str | None = check_elevation(trantorian)
    if needed is None:
        return None
    return needed if needed in tile_contents else None

def find_ressources(trantorian: trantorian_t, tiles: tuple, client_socket: socket.socket) -> None:
    """move toward food if running low, otherwise move toward the next needed stone"""
    if trantorian.food <= 10:
        for index, tile_contents in enumerate(tiles):
            if "food" in tile_contents:
                move_to_tile(index, client_socket)
                take_object(client_socket, "food")
                return
        forward(client_socket)
    else:
        for index, tile_contents in enumerate(tiles):
            stone: str | None = missing_stone(trantorian, tile_contents)
            if stone is not None:
                move_to_tile(index, client_socket)
                take_object(client_socket, stone)
                return
        forward(client_socket)

def game_loop(zappy_map: map_t, client_socket: socket.socket) -> int:
    """main loop: continuously update inventory, look around, find resources and attempt elevation"""
    trantorian: trantorian_t = trantorian_t()

    look: tuple
    while 1:
        result: trantorian_t = get_inventory(trantorian, client_socket)
        if result is not None:
            trantorian = result
        look: list = handle_look(client_socket)
        find_ressources(trantorian, look, client_socket)
        trantorian = handle_elevation(trantorian, client_socket)
    return SUCCESS
