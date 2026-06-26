##
## EPITECH PROJECT, 2026
## message
## File description:
## handle the message send to and received from the server
##

import sys
import socket 

import macros
from macros import *
from utils import bcolors

BROADCAST_RECEIVE: list = []

def handle_broadcast(response: str):
    """get the text received and print it"""
    parts: tuple = response.split(", ", 1)
    direction: str = parts[0].split(" ")[1].strip(",")
    text: str = parts[1] if len(parts) > 1 else ""
    BROADCAST_RECEIVE.append({"direction": int(direction), "text": text})
    if macros.SHOW_LOG:
        print(f"{bcolors.OKBLUE}[RECV]{bcolors.ENDC} {bcolors.OKCYAN} {BROADCAST_RECEIVE}{bcolors.ENDC}")

def handle_eject(response):
    """get the ejection coordinates and print it"""
    parts: tuple = response.split(": ")
    direction: str = parts[1] if len(parts) > 1 else "unknown" 
    if macros.SHOW_LOG:
        print(f"{bcolors.OKBLUE}[INFO]{bcolors.ENDC} {bcolors.OKGREEN}Ejected from direction {direction}{bcolors.ENDC}")

def send_message(client_socket: socket.socket, data: bytes) -> None:
    """send data to the server and exit cleanly if the connection is lost"""
    try:
        client_socket.send(data)
        if macros.SHOW_LOG:
            print(f"{bcolors.OKBLUE}[SEND]{bcolors.ENDC} {bcolors.OKCYAN}{data.decode().strip()}{bcolors.ENDC}")
    except (BrokenPipeError, OSError):
        print(f"{bcolors.FAIL}Connection to server lost.{bcolors.ENDC}")
        sys.exit(0)

def receive_message(client_socket: socket.socket) -> str:
    """handle the responses from the server and exit safely on player death"""
    response: str = None

    try:
        response = client_socket.recv(MSG_SIZE).decode("utf-8").strip()
    except (BrokenPipeError, ConnectionResetError, OSError):
        print(f"{bcolors.FAIL}Connection to server lost.{bcolors.ENDC}")
        sys.exit(0)
    if not response:
        print(f"{bcolors.WARNING}Server closed the connection.{bcolors.ENDC}")
        sys.exit(0)
    if response == "dead":
        print(f"{bcolors.OKGREEN}Player {macros.PLAYER_NUMBER} is dead at level {PLAYER_LEVEL}, exiting.{bcolors.ENDC}")
        sys.exit(0)
    if response.startswith("message"):
        handle_broadcast(response)
        return receive_message(client_socket)
    if response.startswith("eject:"):
        handle_eject(response)
        return receive_message(client_socket)
    if macros.SHOW_LOG:
        print(f"{bcolors.OKBLUE}[RECV]{bcolors.ENDC} {bcolors.OKCYAN}{response}{bcolors.ENDC}")
    return response
