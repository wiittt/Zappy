##
## EPITECH PROJECT, 2026
## parsing
## File description:
## get the arguments and check the errors
##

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
    print(f"{bcolors.WARNING}USAGE: ./zappy_ai -p port -n name -h machine{bcolors.ENDC}")

def parsing(argv):
    """assure the program can be safely lauched and
    retreive the starting arguments"""
    port: int | None = None
    name: str = None
    machine: str = None
    nb_args: int = len(argv)

    if nb_args != 7:
        return None
    for i in range(nb_args):
        if i + 1 >= nb_args:
            break
        if argv[i] == "-p":
            if not argv[i + 1].isnumeric():
                return None
            port = int(argv[i + 1])
            if port <= 0 or port > 65535:
                return None
        if argv[i] == "-n":
            name = argv[i + 1]
        if argv[i] == "-h":
            machine = argv[i + 1]
    if port is None or machine is None or name is None:
        return None

    return Parsing_t(port, name, machine)
