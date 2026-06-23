##
## EPITECH PROJECT, 2026
## macros
## File description:
## all of the macros used for the ai
##

SUCCESS = 0
MAX_ARG = 7             #? Maximum number of arguments expected.
INVENTORY_SIZE = 7      #? Maximum number of arguments in the player's inventory: 6 stones and the food.
NEED_FOOD = 10          #? Number from witch the player need to start looking for food.
MSG_SIZE = 2048         #? Maximum size of a message in bytes.

SERVER_OK = "WELCOME"
SOCKET_ERROR = "ko"     #? The socket didn't get the right answer.
SOCKET_SUCCESS = "ok"   #? The socket got the right answer.

NO_ELEVATION = 0
ELEVATION = 1
ERROR_ARG = 84          #? The argument does not match the format expected.
MAP_ERROR = 84          #? Failed to initialyze the map.
CONNECTION_ERROR = 84   #? Failed to connect to the server.

NO_SLOTS = 0            #? Fork condition, if there is enought space to add a player.
ALIVE = 1               #? Allows the main loop to run.
SCOUT_MIN_FOOD = 5      #? Amount of food from witch the scout will start looking for it.
COLLECTOR_MIN_FOOD = 10
SURVIVOR_MIN_FOOD = 25
