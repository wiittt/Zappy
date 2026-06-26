##
## EPITECH PROJECT, 2026
## scout
## File description:
## ai behavior, prioritize exploration
##

import socket

from macros import *
from strategy import Strategy
from commands import forward
from trantorian import trantorian_t

class Scout(Strategy):
    """prioritizes exploration over collection, moves more aggressively, forks frequently
    to expand the team, shares resource locations via broadcast so collectors can follow."""
    def explore(self, player_socket: socket.socket) -> None:
        """always go forward to explore as fast as possible"""
        forward(player_socket)

    def prioritize(self, trantorian: trantorian_t) -> int:
        """food threshold, start looking for food below a certain amount"""
        return SCOUT_MIN_FOOD

    def should_coordinate(self, trantorian: trantorian_t) -> bool:
        """never try to coordinate with teammates for elevation"""
        return False

    def should_kick(self, trantorian: trantorian_t) -> bool:
        """never push away other player"""
        return False
