##
## EPITECH PROJECT, 2026
## spartacus
## File description:
## When a free man dies, he loses the pleasure of life.
## A slave loses his pain. Death is the only freedom a slave knows.
## That's why he's not afraid of it. That's why we'll win.
##

import socket
import random

from macros import *
from strategy import Strategy
from trantorian import trantorian_t
from commands import forward, left, right

class Spartacus(Strategy):
    """Death comes to us all. Press me again and you shall find yours."""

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
        return True
