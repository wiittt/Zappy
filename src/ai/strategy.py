##
## EPITECH PROJECT, 2026
## strategy
## File description:
## the behavior of the different types of trantorians
##

import socket
import random

from trantorian import trantorian_t
from commands import forward, left, right

class Strategy:

    def explore(self, player_socket: socket.socket) -> None:
        """called when nothing useful is visible"""
        raise NotImplementedError

    def prioritize(self, trantorian: trantorian_t) -> int:
        """returns the food threshold below which food is prioritized over stones"""
        raise NotImplementedError

    def should_coordinate(self, trantorian: trantorian_t) -> bool:
        """returns True if the AI should broadcast and seek teammates"""
        raise NotImplementedError
    
    def should_kick(self, trantorian: trantorian_t) -> bool:
        """return True if the AI should kick other Ai when finding one"""
        raise NotImplementedError
