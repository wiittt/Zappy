##
## EPITECH PROJECT, 2026
## main
## File description:
## the main
##

import socket
import sys
from parsing import *
from macros import *

def connect_to_server(host, port):
    my_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    my_socket.connect((host, port)) 
    return my_socket

def main():
    parse = parsing(sys.argv)
    if parse is None:
        print_help()
        return ERROR_ARG

    print(f"Port: {parse.port}")
    print(f"Name: {parse.name}")
    print(f"Machine: {parse.machine}")
    return SUCCESS

if __name__ == "__main__":
    sys.exit(main())

"""     my_socket = connect_to_server("localhost", PORT)

    welcome = my_socket.recv(MSG_SIZE).decode("utf-8")
    print(f"Received: {welcome}")
    response = my_socket.recv(MSG_SIZE).decode("utf-8")
    print(f"Received: {response}") """
