##
## EPITECH PROJECT, 2026
## commands
## File description:
## handle the commands
##

from message import receive_message
from macros import *

#? Movements

def forward(socket):
    socket.send(b"Forward\n")
    response = receive_message(socket)
    return response

def right(socket):
    socket.send(b"Right\n")
    response = receive_message(socket)
    return response

def left(socket):
    socket.send(b"Left\n")
    response = receive_message(socket)
    return response

#? Actions

def look_arround(socket):
    socket.send(b"Look\n")
    tiles = receive_message(socket)
    return tiles

def inventory(socket):
    socket.send(b"Inventory\n")
    inv = receive_message(socket)
    return inv

def broadcast_text(socket, text):
    socket.send(b"Broadcast \"" + text.encode() + b"\"\n")
    response = receive_message(socket)
    return response

#? Infos

def number_if_teams_unused_slots(socket):
    socket.send(b"Connect_nbr\n")
    nb_teams = receive_message(socket)
    return nb_teams

def fork_a_player(socket):
    socket.send(b"Fork\n")
    response = receive_message(socket)
    return response

def eject_player_from_this_tile(socket):
    socket.send(b"Eject\n")
    response = receive_message(socket)
    return response

#? Interact

def take_object(socket, obj):
    socket.send(b"Take \"" + obj.encode() + b"\"\n")
    response = receive_message(socket)
    return response

def set_object_down(socket, obj):
    socket.send(b"Set \"" + obj.encode() + b"\"\n")
    response = receive_message(socket)
    return response

def start_incantation(socket):
    socket.send(b"Incantation\n")
    incantation = receive_message(socket)
    return incantation
