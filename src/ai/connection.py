##
## EPITECH PROJECT, 2026
## connection
## File description:
## handle the connection between the client and the server
##

import socket
from macros import *

from message import receive_message, send_message

def connect_to_server(host: str, port: int) -> socket.socket | int:
    """create the AI socket and wait for the WELCOME response from the server"""
    try:
        client_socket: socket.socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((host, port))
    except ConnectionRefusedError:
        print(f"Connection refused: no server running on {host}:{port}")
        return CONNECTION_ERROR
    except OSError as e:
        print(f"Connection failed: {e}")
        return CONNECTION_ERROR
    response: str = receive_message(client_socket)
    if response != "WELCOME":
        return CONNECTION_ERROR
    return client_socket

def handle_connection(port: int, team_name: str, host: str) -> socket.socket | int:
    """wait for the connexion to be validated then get the ai number"""
    try:
        client_socket: socket.socket = connect_to_server(host, port)
        if client_socket == CONNECTION_ERROR:
            return CONNECTION_ERROR
        client_socket.send(team_name.encode() + b"\n")
        client_num: str = receive_message(client_socket)
        if not client_num.isnumeric() or int(client_num) == 0:
            return CONNECTION_ERROR
        return client_socket
    except Exception as e:
        print(f"Unexpected error during connection: {e}")
        return CONNECTION_ERROR
