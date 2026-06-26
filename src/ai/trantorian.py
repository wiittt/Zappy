##
## EPITECH PROJECT, 2026
## trantorian
## File description:
## the infos about the trantorian 
##

class stones_t:
    def __init__(self):
        self.stones_name = {
            "linemate": 0,
            "deraumere": 0,
            "sibur": 0,
            "mendiane": 0,
            "phiras": 0,
            "thystame": 0
        }

class trantorian_t:
    """player infos, it's food, current level and number of stones"""
    def __init__(self):
        self.food = 10
        self.level = 1
        self.stones = stones_t()
