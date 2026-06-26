##
## EPITECH PROJECT, 2026
## behavior
## File description:
## handle the behavior of the player
##

import socket 

from utils import *
from handle_actions import *
from strategy import Strategy
from elevation import check_elevation, handle_elevation, check_players_on_tile

def find_ressources(trantorian: trantorian_t, tiles: tuple,
                    player_socket: socket.socket, strategy: Strategy) -> None:
    if trantorian.food <= strategy.prioritize(trantorian):
        if not get_food(player_socket, tiles):
            strategy.explore(player_socket)
    elif strategy.should_kick(trantorian) and tiles[0].count("player") > 1:
        eject_player_from_this_tile(player_socket)
    elif get_stone(player_socket, trantorian, tiles):
        pass
    elif strategy.should_coordinate(trantorian):
        if not search_for_player(player_socket, trantorian, strategy):
            strategy.explore(player_socket)
    else:
        strategy.explore(player_socket)

def game_loop(player_socket: socket.socket, strategy: Strategy, trantorian: trantorian_t) -> int:
    """main loop: continuously update inventory, look around, find resources and attempt elevation"""
    result = get_inventory(trantorian, player_socket)

    if result is not None:
        trantorian = result
    while ALIVE:
        look = handle_look(player_socket)
        if check_elevation(trantorian) is None and check_players_on_tile(trantorian.level, look[0]):
            handle_elevation(trantorian, player_socket)
            continue            
        if number_of_teams_unused_slots(player_socket) == NO_SLOTS:
            fork_a_player(player_socket)           
        find_ressources(trantorian, look, player_socket, strategy)        
        result = get_inventory(trantorian, player_socket)
        if result is not None:
            trantorian = result
