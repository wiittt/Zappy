##
## EPITECH PROJECT, 2026
## test_parsing
## File description:
## test the parsing exceptions
##

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '../../src/ai'))

from parsing import parsing, Parsing_t

def test_valid_args():
    result = parsing(["zappy_ai", "-p", "8080", "-n", "bababoy", "-h", "localhost"])
    assert result is not None
    assert result.port == 8080
    assert result.name == "bababoy"
    assert result.machine == "localhost"

def test_missing_args():
    assert parsing(["zappy_ai", "-p", "8080"]) is None

def test_invalid_port():
    assert parsing(["zappy_ai", "-p", "abc", "-n", "bababoy", "-h", "localhost"]) is None

def test_wrong_arg_count():
    assert parsing(["zappy_ai", "-p", "8080", "-n", "bababoy"]) is None

def test_args_different_order():
    result = parsing(["zappy_ai", "-n", "bababoy", "-h", "localhost", "-p", "8080"])
    assert result is not None
    assert result.port == 8080

def test_port_zero():
    assert parsing(["zappy_ai", "-p", "0", "-n", "bababoy", "-h", "localhost"]) is None
    