##
## EPITECH PROJECT, 2026
## macros
## File description:
## all of the macros used for the ai
##

SHOW_LOG = False        #? Flag use to display the log between the AI and the server.
PLAYER_NUMBER = 0       #? ID send by the server at the start of the program to identify the player.
PLAYER_LEVEL = 1        #? The current level of the player.
SUCCESS = 0             #? Everything works as excpected.
REQUIRED_ARG = 7        #? Required arguments for the program to work.
MAX_ARGS = 8             #? Maximum number of arguments expected.
MSG_SIZE = 2048         #? Maximum size of a message in bytes.
MIN_PORT = 0            #? Minimum value of a valid port number.
MAX_PORT = 65535        #? Maximum value of a valid port number.

SERVER_OK = "WELCOME"   #? Excpected answer from the server at the start of the project. 
SOCKET_ERROR = "ko"     #? The socket didn't get the right answer.
SOCKET_SUCCESS = "ok"   #? The socket got the right answer.

ERROR_ARG = 84          #? The argument does not match the format expected.
MAP_ERROR = 84          #? Failed to initialyze the map.
CONNECTION_ERROR = 84   #? Failed to connect to the server.

NO_SLOTS = 0            #? Fork condition, if there is enought space to add a player.
ALIVE = 1               #? Allows the main loop to run.
INVENTORY_SIZE = 7      #? Maximum number of arguments in the player's inventory: 6 stones and the food.
NEED_FOOD = 10          #? Number from witch the player need to start looking for food.
SCOUT_MIN_FOOD = 5      #? Amount of food from witch the scout will start looking for it.
COLLECTOR_MIN_FOOD = 10
SURVIVOR_MIN_FOOD = 25
