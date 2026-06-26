##
## EPITECH PROJECT, 2026
## connection
## File description:
## handle the connection between the client and the server
##

import socket

import macros
from macros import *
from utils import bcolors

from message import receive_message, send_message

def connect_to_server(host: str, port: int) -> socket.socket | int:
    """create the AI socket and wait for the WELCOME response from the server"""
    response: str = None
    client_socket: socket.socket = None

    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((host, port))
    except ConnectionRefusedError:
        print(f"{bcolors.FAIL}Connection refused: no server running on {bcolors.UNDERLINE}{host}:{port}{bcolors.ENDC}")
        return CONNECTION_ERROR
    except OSError as error:
        print(f"{bcolors.FAIL}Connection failed: {bcolors.UNDERLINE}{error}{bcolors.ENDC}")
        return CONNECTION_ERROR
    response = receive_message(client_socket)
    if response != SERVER_OK:
        return CONNECTION_ERROR
    return client_socket

def handle_connection(port: int, team_name: str, host: str) -> socket.socket | int:
    """wait for the connexion to be validated then get the ai number"""
    client_num: str = None
    client_socket: socket.socket = None

    try:
        client_socket = connect_to_server(host, port)
        if client_socket == CONNECTION_ERROR:
            return CONNECTION_ERROR
        send_message(client_socket, team_name.encode() + b"\n")
        client_num = receive_message(client_socket)
        if not client_num.isnumeric() or int(client_num) == 0:
            return CONNECTION_ERROR
        macros.PLAYER_NUMBER = client_num
        return client_socket
    except Exception as error:
        print(f"{bcolors.FAIL}Unexpected error during connection: {bcolors.UNDERLINE}{error}{bcolors.ENDC}")
        return CONNECTION_ERROR
