##
## EPITECH PROJECT, 2026
## commands
## File description:
## handle the commands
##

from message import receive_message
from macros import *

#? Movements

def forward(socket) -> str:
    socket.send(b"Forward\n")
    response: str = receive_message(socket)
    return response

def right(socket) -> str:
    socket.send(b"Right\n")
    response: str = receive_message(socket)
    return response

def left(socket) -> str:
    socket.send(b"Left\n")
    response: str = receive_message(socket)
    return response

#? Actions

def look_arround(socket) -> str:
    socket.send(b"Look\n")
    tiles = receive_message(socket)
    return tiles

def inventory(socket) -> str:
    socket.send(b"Inventory\n")
    inv: str = receive_message(socket)
    return inv

def broadcast_text(socket, text) -> str:
    socket.send(b"Broadcast \"" + text.encode() + b"\"\n")
    response: str = receive_message(socket)
    return response

#? Infos

def number_if_teams_unused_slots(socket) -> int:
    socket.send(b"Connect_nbr\n")
    nb_teams: str = receive_message(socket)
    return int(nb_teams)

def fork_a_player(socket) -> str:
    socket.send(b"Fork\n")
    response: str = receive_message(socket)
    return response

def eject_player_from_this_tile(socket) -> str:
    socket.send(b"Eject\n")
    response: str = receive_message(socket)
    return response

#? Interact

def take_object(socket, obj) -> str:
    socket.send(b"Take \"" + obj.encode() + b"\"\n")
    response: str = receive_message(socket)
    return response

def set_object_down(socket, obj) -> str:
    socket.send(b"Set \"" + obj.encode() + b"\"\n")
    response: str = receive_message(socket)
    return response

def start_incantation(socket) -> str:
    socket.send(b"Incantation\n")
    incantation: str = receive_message(socket)
    return incantation
