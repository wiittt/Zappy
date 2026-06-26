##
## EPITECH PROJECT, 2026
## collector
## File description:
## ai behavior that will prioritize stones over communication and food
##

import socket
import random

from macros import *
from strategy import Strategy
from trantorian import trantorian_t
from commands import forward, left, right

class Collector(Strategy):
    """prioritizes stone collection, coordinates actively for elevation"""

    def explore(self, player_socket: socket.socket) -> None:
        """random movement when nothing useful is visible"""
        random.choice([forward, left, right])(player_socket)

    def prioritize(self, trantorian: trantorian_t) -> int:
        """food threshold, start looking for food below a certain amount"""
        return COLLECTOR_MIN_FOOD

    def should_coordinate(self, trantorian: trantorian_t) -> bool:
        """always try to coordinate with teammates for elevation"""
        return True

    def should_kick(self, trantorian: trantorian_t) -> bool:
        """never push away other player"""
        return False
