##
## EPITECH PROJECT, 2026
## test_elevation
## File description:
## handle the elevation excecution
##

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from elevation import check_elevation, trantorian_t, stones_t

def make_trantorian(level, stones):
    t = trantorian_t()
    t.level = level
    for k, v in stones.items():
        t.stones.stones_name[k] = v
    return t

def test_level1_ready():
    t = make_trantorian(1, {"linemate": 1})
    assert check_elevation(t) is None

def test_level1_missing():
    t = make_trantorian(1, {"linemate": 0})
    assert check_elevation(t) == "linemate"

def test_level2_ready():
    t = make_trantorian(2, {"linemate": 1, "deraumere": 1, "sibur": 1})
    assert check_elevation(t) is None

def test_level2_missing_sibur():
    t = make_trantorian(2, {"linemate": 1, "deraumere": 1, "sibur": 0})
    assert check_elevation(t) == "sibur"

def test_max_level():
    t = make_trantorian(8, {})

    assert check_elevation(t) == "max_level"
