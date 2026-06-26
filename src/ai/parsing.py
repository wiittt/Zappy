##
## EPITECH PROJECT, 2026
## parsing
## File description:
## get the arguments and check the errors
##

import macros
from macros import *
from utils import bcolors
class Parsing_t:
    """stock the starting arguments:
    port: Network port on which the server is listening.
    name: Name of the team to join.
    machine: (Optional) The server host. Default is localhost"""
    def __init__(self, port: int, name: str, machine: str):
        self.port = port
        self.name = name
        self.machine = machine

def print_help():
    print(f"{bcolors.WARNING}USAGE: ./zappy_ai -p port -n name -h machine -l display logs{bcolors.ENDC}")

def parsing(argv):
    """assure the program can be safely lauched and
    retreive the starting arguments"""
    index: int = 1
    port: int | None = None
    name: str = None
    machine: str = None
    nb_args: int = len(argv)

    if nb_args != REQUIRED_ARG and nb_args != MAX_ARGS:
        return None
    while index < nb_args:
        if argv[index] == "-p":
            if index + 1 >= nb_args or not argv[index + 1].isnumeric():
                return None
            port = int(argv[index + 1])
            if port <= MIN_PORT or port > MAX_PORT:
                return None
            index += 2
        elif argv[index] == "-n":
            if index + 1 >= nb_args:
                return None
            name = argv[index + 1]
            index += 2  
        elif argv[index] == "-h":
            if index + 1 >= nb_args:
                return None
            machine = argv[index + 1]
            index += 2   
        elif argv[index] == "-l":
            macros.SHOW_LOG = True
            index += 1
        else:
            return None
    if port is None or machine is None or name is None:
        return None
    return Parsing_t(port, name, machine)
