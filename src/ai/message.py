##
## EPITECH PROJECT, 2026
## message
## File description:
## handle the message send to and received from the server
##

import sys
import socket 

from macros import *

def handle_broadcast(response: str):
    """get the text received and print it"""
    parts: tuple = response.split(", ", 1)
    direction: str = parts[0].split(" ")[1]
    text: str = parts[1] if len(parts) > 1 else ""

    print(f"Broadcast received from direction {direction}: {text}")

def handle_eject(response):
    """get the ejection coordinates and print it"""
    parts: tuple = response.split(": ")
    direction: str = parts[1] if len(parts) > 1 else "unknown"

    print(f"Ejected from direction {direction}")

def receive_message(client_socket: socket.socket) -> str:
    """handle the responses from the server and exit safely on player death"""
    response: str = client_socket.recv(MSG_SIZE).decode("utf-8").strip()

    if response == "dead":
        print("Player is dead, exiting.")
        sys.exit(0)
    if response.startswith("message"):
        handle_broadcast(response)
        return receive_message(client_socket)
    if response.startswith("eject:"):
        handle_eject(response)
        return receive_message(client_socket)
    return response
