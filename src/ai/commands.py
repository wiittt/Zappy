##
## EPITECH PROJECT, 2026
## commands
## File description:
## handle the commands
##

from macros import *

#? Movements
def forward(socket):
    socket.send(b"Forward\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

def right(socket):
    socket.send(b"Right\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

def left(socket):
    socket.send(b"Left\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

#? Actions

def look_arround(socket):
    socket.send(b"Look\n")
    response = socket.recv(MSG_SIZE).decode("utf-8")
    return response

def inventory(socket):
    socket.send(b"Inventory\n")
    response = socket.recv(MSG_SIZE).decode("utf-8")
    return response

def broadcast_text(socket, text):
    socket.send(b"Broadcast " + text.encode() + b"\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

#? Infos

def number_if_teams_unused_slots(socket):
    socket.send(b"Connect_nbr\n")
    response = socket.recv(MSG_SIZE).decode("utf-8")
    return response

def fork_a_player(socket):
    socket.send(b"Fork\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

def eject_player_from_this_tile(socket):
    socket.send(b"Eject\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

#? Interact

def take_object(socket, obj):
    #! définir obj
    socket.send(b"Take " + obj.encode() + b"\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

def set_object_down(socket, obj):
    #! définir obj
    socket.send(b"Set " + obj.encode() + b"\n")
    return SOCKET_ERROR if socket.recv(MSG_SIZE).decode("utf-8") == SOCKET_ERROR else SOCKET_SUCCESS

def start_incantation(socket):
    socket.send(b"Incantation\n")
    response = socket.recv(MSG_SIZE).decode("utf-8")
    return response
