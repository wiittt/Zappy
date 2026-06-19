##
## EPITECH PROJECT, 2026
## test_commands
## File description:
## handle the commands safety
##

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from unittest.mock import MagicMock, patch

def make_socket(response: str):
    mock = MagicMock()
    mock.recv.return_value = response.encode()
    return mock

def test_forward():
    from commands import forward
    sock = make_socket("ok\n")
    assert forward(sock) == "ok"

def test_right():
    from commands import right
    sock = make_socket("ok\n")
    assert right(sock) == "ok"

def test_left():
    from commands import left
    sock = make_socket("ok\n")
    assert left(sock) == "ok"

def test_look_around():
    from commands import look_arround
    sock = make_socket("[player, food, , ]\n")
    result = look_arround(sock)
    assert "player" in result

def test_inventory():
    from commands import inventory
    sock = make_socket("[food 20, linemate 1, deraumere 0, sibur 0, mendiane 0, phiras 0, thystame 0]\n")
    result = inventory(sock)
    assert "food" in result

def test_take_object():
    from commands import take_object
    sock = make_socket("ok\n")
    assert take_object(sock, "linemate") == "ok"

def test_set_object_down():
    from commands import set_object_down
    sock = make_socket("ok\n")
    assert set_object_down(sock, "linemate") == "ok"

def test_broadcast_text():
    from commands import broadcast_text
    sock = make_socket("ok\n")
    assert broadcast_text(sock, "level 1") == "ok"

def test_start_incantation():
    from commands import start_incantation
    sock = make_socket("Elevation underway\n")
    sock.recv.side_effect = [b"Elevation underway\n", b"Current level: 2\n"]
    result = start_incantation(sock)
    assert "Elevation underway" in result
