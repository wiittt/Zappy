##
## EPITECH PROJECT, 2026
## message
## File description:
## handle the message send to and received from the server
##

from macros import *
import sys

def handle_broadcast(response):
    parts = response.split(", ", 1)
    direction = parts[0].split(" ")[1]
    text = parts[1] if len(parts) > 1 else ""
    print(f"Broadcast received from direction {direction}: {text}")

def handle_eject(response):
    parts = response.split(": ")
    direction = parts[1] if len(parts) > 1 else "unknown"
    print(f"Ejected from direction {direction}")

def receive_message(sock) -> str:
    response = sock.recv(MSG_SIZE).decode("utf-8").strip()

    if response == "dead":
        print("Player is dead, exiting.")
        sys.exit(0)
    if response.startswith("message"):
        handle_broadcast(response)
        return receive_message(sock)
    if response.startswith("eject:"):
        handle_eject(response)
        return receive_message(sock)
    return response
