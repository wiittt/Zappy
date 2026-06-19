##
## EPITECH PROJECT, 2026
## commands
## File description:
## handle the commands
##

import socket

from message import receive_message, send_message
from macros import *

#? Movements

def forward(player_socket: socket.socket) -> str:
    """send the forward message to the server"""
    send_message(player_socket, b"Forward\n")
    response: str = receive_message(player_socket)
    return response 

def right(player_socket: socket.socket) -> str:
    """send the right turn command to the server"""
    send_message(player_socket, b"Right\n")
    response: str = receive_message(player_socket)
    return response

def left(player_socket: socket.socket) -> str:
    """send the left turn command to the server"""
    send_message(player_socket, b"Left\n")
    response: str = receive_message(player_socket)
    return response

#? Actions

def look_arround(player_socket: socket.socket) -> str:
    """send the look command and return the visible tiles as a raw string"""
    send_message(player_socket, b"Look\n")
    tiles: str = receive_message(player_socket)
    return tiles

def inventory(player_socket: socket.socket) -> str:
    """send the inventory command and return the player's resources and food as a raw string"""
    send_message(player_socket, b"Inventory\n")
    inv: str = receive_message(player_socket)
    return inv

def broadcast_text(player_socket: socket.socket, text: str) -> str:
    """broadcast a message to all players on the map"""
    send_message(player_socket, b"Broadcast \"" + text.encode() + b"\"\n")
    response: str = receive_message(player_socket)
    return response

#? Infos

def number_of_teams_unused_slots(player_socket: socket.socket) -> int:
    """return the number of remaining connection slots for the team"""
    send_message(player_socket, b"Connect_nbr\n")
    nb_teams: str = receive_message(player_socket)
    if nb_teams.startswith("ko") or not nb_teams.isnumeric():
        return 0
    return int(nb_teams)

def fork_a_player(player_socket: socket.socket) -> str:
    """send the fork command to lay an egg and open a new team slot"""
    send_message(player_socket, b"Fork\n")
    response: str = receive_message(player_socket)
    return response

def eject_player_from_this_tile(player_socket: socket.socket) -> str:
    """send the eject command to push all players off the current tile"""
    send_message(player_socket, b"Eject\n")
    response: str = receive_message(player_socket)
    return response

#? Interact

def take_object(player_socket: socket.socket, obj: str) -> str:
    """send the take command to pick up an object from the current tile"""
    send_message(player_socket, b"Take \"" + obj.encode() + b"\"\n")
    response: str = receive_message(player_socket)
    return response

def set_object_down(player_socket: socket.socket, obj: str) -> str:
    """send the set command to drop an object on the current tile"""
    send_message(player_socket, b"Set \"" + obj.encode() + b"\"\n")
    response: str = receive_message(player_socket)
    return response

def start_incantation(client_socket: socket.socket) -> str:
    """send the incantation command to attempt an elevation ritual"""
    send_message(client_socket, b"Incantation\n")
    response: str = receive_message(client_socket)
    if response.startswith("Elevation underway"):
        level_line: str = receive_message(client_socket)
        return response + "\n" + level_line
    return response
