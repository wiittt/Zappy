##
## EPITECH PROJECT, 2026
## test_strategy
## File description:
## test the strategy personalities
##

import os
import sys
import pytest
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from unittest.mock import MagicMock

from scout import Scout
from strategy import Strategy
from survivor import Survivor
from collector import Collector
from spartacus import Spartacus
from elevation import trantorian_t
from macros import COLLECTOR_MIN_FOOD, SCOUT_MIN_FOOD, SURVIVOR_MIN_FOOD

def make_trantorian(level=1, food=20):
    t = trantorian_t()
    t.level = level
    t.food = food
    return t

def make_socket():
    mock = MagicMock()
    mock.recv.return_value = b"ok\n"
    return mock

#? Strategy
def test_strategy_raises_not_implemented():
    s = Strategy()

    with pytest.raises(NotImplementedError):
        s.explore(make_socket())
    with pytest.raises(NotImplementedError):
        s.prioritize(make_trantorian())
    with pytest.raises(NotImplementedError):
        s.should_coordinate(make_trantorian())

def test_strategy_should_kick_raises_not_implemented():
    s = Strategy()

    with pytest.raises(NotImplementedError):
        s.should_kick(make_trantorian())

#?Collector
def test_collector_prioritize():
    c = Collector()

    assert c.prioritize(make_trantorian()) == COLLECTOR_MIN_FOOD

def test_collector_should_coordinate():
    c = Collector()

    assert c.should_coordinate(make_trantorian()) is True

def test_collector_explore_does_not_crash():
    c = Collector()
    c.explore(make_socket())

#?Scout
def test_scout_prioritize():
    s = Scout()

    assert s.prioritize(make_trantorian()) == SCOUT_MIN_FOOD

def test_scout_should_not_coordinate():
    s = Scout()

    assert s.should_coordinate(make_trantorian()) is False

def test_scout_explore_does_not_crash():
    s = Scout()
    s.explore(make_socket())

#?Survivor
def test_survivor_prioritize():
    s = Survivor()

    assert s.prioritize(make_trantorian()) == SURVIVOR_MIN_FOOD

def test_survivor_should_not_coordinate():
    s = Survivor()

    assert s.should_coordinate(make_trantorian()) is False

def test_survivor_explore_does_not_crash():
    s = Survivor()
    s.explore(make_socket())

#?Spartacus
def test_spartacus_prioritize():
    s = Spartacus()
    assert s.prioritize(make_trantorian()) == COLLECTOR_MIN_FOOD

def test_spartacus_should_coordinate():
    s = Spartacus()
    assert s.should_coordinate(make_trantorian()) is True

def test_spartacus_should_kick():
    s = Spartacus()

    assert s.should_kick(make_trantorian()) is True

def test_spartacus_explore_does_not_crash():
    s = Spartacus()

    s.explore(make_socket())
