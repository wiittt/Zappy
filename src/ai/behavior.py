##
## EPITECH PROJECT, 2026
## behavior
## File description:
## handle the behavior of the player
##

import socket 

from handle_actions import *
from strategy import Strategy
from trantorian import trantorian_t
from elevation import handle_elevation

def find_ressources(trantorian: trantorian_t, tiles: tuple,
                    player_socket: socket.socket, strategy: Strategy) -> None:
    if trantorian.food <= strategy.prioritize(trantorian):
        get_food(player_socket, tiles)
    elif strategy.should_coordinate(trantorian):
        search_for_player(player_socket, trantorian)
    else:
        get_stone(player_socket, trantorian, tiles)
        strategy.explore(player_socket)

def game_loop(player_socket: socket.socket, strategy: Strategy) -> int:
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
        find_ressources(trantorian, look, player_socket, strategy)
        trantorian = handle_elevation(trantorian, player_socket)
    return SUCCESS
