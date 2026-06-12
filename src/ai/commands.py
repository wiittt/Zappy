##
## EPITECH PROJECT, 2026
## commands
## File description:
## handle the commands
##

import socket

from message import receive_message
from macros import *

#? Movements

def forward(client_socket: socket.socket) -> str:
    """send the forward message to the server"""
    client_socket.send(b"Forward\n")
    response: str = receive_message(client_socket)
    return response

def right(client_socket: socket.socket) -> str:
    """send the right turn command to the server"""
    client_socket.send(b"Right\n")
    response: str = receive_message(client_socket)
    return response

def left(client_socket: socket.socket) -> str:
    """send the left turn command to the server"""
    client_socket.send(b"Left\n")
    response: str = receive_message(client_socket)
    return response

#? Actions

def look_arround(client_socket: socket.socket) -> str:
    """send the look command and return the visible tiles as a raw string"""
    client_socket.send(b"Look\n")
    tiles: str = receive_message(client_socket)
    return tiles

def inventory(client_socket: socket.socket) -> str:
    """send the inventory command and return the player's resources and food as a raw string"""
    client_socket.send(b"Inventory\n")
    inv: str = receive_message(client_socket)
    return inv

def broadcast_text(client_socket: socket.socket, text: str) -> str:
    """broadcast a message to all players on the map"""
    client_socket.send(b"Broadcast \"" + text.encode() + b"\"\n")
    response: str = receive_message(client_socket)
    return response

#? Infos

def number_of_teams_unused_slots(client_socket: socket.socket) -> int:
    """return the number of remaining connection slots for the team"""
    client_socket.send(b"Connect_nbr\n")
    nb_teams: str = receive_message(client_socket)
    return int(nb_teams)

def fork_a_player(client_socket: socket.socket) -> str:
    """send the fork command to lay an egg and open a new team slot"""
    client_socket.send(b"Fork\n")
    response: str = receive_message(client_socket)
    return response

def eject_player_from_this_tile(client_socket: socket.socket) -> str:
    """send the eject command to push all players off the current tile"""
    client_socket.send(b"Eject\n")
    response: str = receive_message(client_socket)
    return response

#? Interact

def take_object(client_socket: socket.socket, obj: str) -> str:
    """send the take command to pick up an object from the current tile"""
    client_socket.send(b"Take \"" + obj.encode() + b"\"\n")
    response: str = receive_message(client_socket)
    return response

def set_object_down(client_socket: socket.socket, obj: str) -> str:
    """send the set command to drop an object on the current tile"""
    client_socket.send(b"Set \"" + obj.encode() + b"\"\n")
    response: str = receive_message(client_socket)
    return response

def start_incantation(client_socket: socket.socket) -> str:
    """send the incantation command to attempt an elevation ritual"""
    client_socket.send(b"Incantation\n")
    incantation: str = receive_message(client_socket)
    return incantation
