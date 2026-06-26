##
## EPITECH PROJECT, 2026
## survivor
## File description:
## ai behavior, only focused on food
##

import socket

from macros import *
from strategy import Strategy
from trantorian import trantorian_t
from commands import forward, left

class Survivor(Strategy):
    """extremely food-conservative, only moves when food is above a high threshold,
    search for food before collecting stones, ensure that the team never fully die."""

    def explore(self, player_socket: socket.socket) -> None:
        """move in a spiral to see the most ressources as possible"""
        left(player_socket)
        forward(player_socket)

    def prioritize(self, trantorian: trantorian_t) -> int:
        """food threshold, start looking for food below a certain amount"""
        return SURVIVOR_MIN_FOOD

    def should_coordinate(self, trantorian: trantorian_t) -> bool:
        """never try to coordinate with teammates for elevation"""
        return False

    def should_kick(self, trantorian: trantorian_t) -> bool:
        """never push away other player"""
        return False
