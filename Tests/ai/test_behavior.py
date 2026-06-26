##
## EPITECH PROJECT, 2026
## test_behavior
## File description:
## test the behavior and handle_actions logic
##

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from unittest.mock import MagicMock, patch

from scout import Scout
from collector import Collector
from behavior import find_ressources
from handle_actions import handle_look, get_food, get_inventory, get_stone
from elevation import trantorian_t


def make_trantorian(food=20, level=1, stones={}):
    t = trantorian_t()
    t.food = food
    t.level = level

    for name, index in stones.items():
        t.stones.stones_name[name] = index
    return t

def make_socket(responses):
    mock = MagicMock()

    if isinstance(responses, list):
        mock.recv.side_effect = [r.encode() for r in responses]
    else:
        mock.recv.return_value = responses.encode()
    return mock

#? Handle action
def test_handle_look_returns_list():
    sock = make_socket("[player, food, , ]\n")
    result = handle_look(sock)

    assert isinstance(result, list)
    assert len(result) > 0

def test_handle_look_player_on_first_tile():
    sock = make_socket("[player, food, , ]\n")
    result = handle_look(sock)

    assert "player" in result[0]

def test_get_inventory_updates_food():
    sock = make_socket("[food 42, linemate 1, deraumere 0, sibur 0, mendiane 0, phiras 0, thystame 0]\n")
    t = make_trantorian(food=5)
    result = get_inventory(t, sock)

    assert result is not None
    assert result.food == 42

def test_get_inventory_updates_stones():
    sock = make_socket("[food 10, linemate 3, deraumere 0, sibur 0, mendiane 0, phiras 0, thystame 0]\n")
    t = make_trantorian()
    result = get_inventory(t, sock)

    assert result.stones.stones_name["linemate"] == 3

def test_get_inventory_wrong_input_returns_none():
    sock = make_socket("[food 10]\n")
    t = make_trantorian()
    result = get_inventory(t, sock)

    assert result is None

def test_get_food_found():
    sock = make_socket(["ok\n", "ok\n", "ok\n", "ok\n"])
    tiles = [["player"], ["food"], [""]]
    result = get_food(sock, tiles)

    assert result is True

def test_get_food_not_found():
    sock = make_socket("ok\n")
    tiles = [["player"], ["linemate"], [""]]
    result = get_food(sock, tiles)

    assert result is False

def test_get_stone_found():
    sock = make_socket(["ok\n", "ok\n", "ok\n", "ok\n"])
    t = make_trantorian(stones={"linemate": 0})
    tiles = [["player"], ["linemate"]]
    result = get_stone(sock, t, tiles)

    assert result is True

def test_get_stone_not_found():
    sock = make_socket("ok\n")
    t = make_trantorian(stones={"linemate": 0})
    tiles = [["player"], ["food"]]
    result = get_stone(sock, t, tiles)

    assert result is False

#? Behavior

def test_find_ressources_seeks_food_when_low():
    sock = make_socket(["ok\n", "ok\n", "ok\n", "ok\n"])
    t = make_trantorian(food=5)
    tiles = [["player"], ["food"], [""]]
    strategy = Collector()

    find_ressources(t, tiles, sock, strategy)

def test_find_ressources_explores_when_nothing_visible():
    sock = make_socket("ok\n")
    t = make_trantorian(food=20)
    tiles = [["player"], [""], [""]]
    strategy = Scout()

    find_ressources(t, tiles, sock, strategy)
