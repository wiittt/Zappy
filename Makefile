##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## compile
##

CC      = gcc
CXX     = clang++

CFLAGS   = -Wall -Wextra -Werror -std=c17
CXXFLAGS = -Wall -Wextra -Werror -std=c++20
CPPFLAGS = -I./include -I./include/server -I./include/server/data -I./include/server/commands 
UUIDLIB  = -luuid

## SERVER COMPILATION

SERVER_NAME	=	zappy_server
SERVER_SRC	=	src/server/main.cpp 											\
			    src/server/serverHandling/server.cpp 							\
				src/server/clients/Player.cpp 									\
				src/server/clients/RequirementsIncantation.cpp 					\
				src/server/parsing/parsing.cpp									\
				src/server/clients/Client.cpp									\
				src/server/serverHandling/network/serverConnections.cpp			\
				src/server/serverHandling/network/socket.cpp					\
				src/server/serverHandling/worldHandling.cpp						\
				src/server/serverHandling/commands/serverCommands.cpp			\
				src/server/serverHandling/commands/serverGuiCmdsHandling.cpp	\
				src/server/serverHandling/commands/serverPlayerCmdsHandling.cpp	\
				src/server/clients/GraphicCommands.cpp							\
				src/server/clients/PlayerCommands.cpp							\
				src/server/data/Team.cpp										\
				src/server/data/Tile.cpp										\
				src/server/data/Egg.cpp											\
				src/Utils/help.cpp

SERVER_OBJ	=	$(SERVER_SRC:.cpp=.o)

## GUI COMPILATION

GUI_NAME = zappy_gui
GUI_LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
GUI_SRC  = src/gui/main.cpp 								\
           src/gui/Application.cpp 							\
           src/gui/core/Core.cpp 							\
		   src/server/serverHandling/network/socket.cpp 	\
           src/gui/network/NetworkClient.cpp 				\
           src/gui/protocol/ProtocolManager.cpp 			\
           src/gui/graphics/RaylibRenderer.cpp 				\
		   src/gui/graphics/CameraPresets.cpp				\
           src/gui/graphics/AssetManager.cpp				\
		   src/gui/graphics/PlayerAnimations.cpp			\
		   src/gui/graphics/Button.cpp						\
		   src/gui/graphics/Settings.cpp					\
		   src/gui/graphics/RaycastHUD.cpp					\

GUI_OBJ  = $(GUI_SRC:.cpp=.o)

## AI COMPILATION

AI_NAME = zappy_ai
AI_TESTS_NAME = test_ai

## TESTS GUI

GUI_TESTS_SRC = Tests/gui/test_NetworkClient.cpp 	\
				Tests/gui/test_Application.cpp		\
				Tests/gui/test_ProtocolManager.cpp	\
                src/gui/Application.cpp 						\
           		src/gui/core/Core.cpp 							\
		   		src/server/serverHandling/network/socket.cpp 	\
           		src/gui/network/NetworkClient.cpp 				\
           		src/gui/protocol/ProtocolManager.cpp 			\
           		src/gui/graphics/RaylibRenderer.cpp				\
		   		src/gui/graphics/CameraPresets.cpp				\
				src/gui/graphics/AssetManager.cpp				\
		   		src/gui/graphics/PlayerAnimations.cpp			\
				src/gui/graphics/Button.cpp						\
		   		src/gui/graphics/Settings.cpp					\
				src/gui/graphics/RaycastHUD.cpp					\

## TESTS SERVER

TEST_SERVER_NAME	=	Tests/server/tests
TEST_SERVER_SRC	=	Tests/server/ParsingServer/tests.cpp 							\
					Tests/server/serverData/dataTests.cpp							\
					Tests/server/serverData/commandTests.cpp						\
					src/server/parsing/parsing.cpp									\
					src/server/serverHandling/network/socket.cpp					\
					src/server/serverHandling/server.cpp							\
					src/server/serverHandling/network/serverConnections.cpp			\
					src/server/serverHandling/commands/serverCommands.cpp			\
					src/server/serverHandling/commands/serverGuiCmdsHandling.cpp	\
					src/server/serverHandling/commands/serverPlayerCmdsHandling.cpp	\
					src/server/serverHandling/worldHandling.cpp						\
					src/server/clients/Player.cpp									\
					src/server/clients/PlayerCommands.cpp							\
					src/server/clients/GraphicCommands.cpp							\
					src/server/clients/Client.cpp									\
					src/server/clients/RequirementsIncantation.cpp 					\
					src/server/data/Team.cpp										\
					src/server/data/Tile.cpp										\
					src/server/data/Egg.cpp											\
					src/Utils/help.cpp

TEST_SERVER_OBJ	=	$(TEST_SERVER_SRC:.cpp=.o)

## RULES

all: zappy_server zappy_gui zappy_ai

zappy_server:	$(SERVER_OBJ)
	$(CXX) $(SERVER_OBJ) -o $(SERVER_NAME) $(CXXFLAGS) $(UUIDLIB)

zappy_gui: $(GUI_OBJ)
	$(CXX) $(GUI_OBJ) -o $(GUI_NAME) $(CXXFLAGS) $(GUI_LIBS)

zappy_ai:
	@which python3 > /dev/null 2>&1 || (echo "python3 not found" && exit 1)
	@echo '#!/bin/sh' > $(AI_NAME)
	@echo 'exec python3 $(CURDIR)/src/ai/main.py "$$@"' >> $(AI_NAME)
	chmod +x $(AI_NAME)

tests_server:	$(TEST_SERVER_OBJ)
	$(CXX) $(TEST_SERVER_OBJ) -o $(TEST_SERVER_NAME) $(CXXFLAGS) $(UUIDLIB) -lcriterion
	./$(TEST_SERVER_NAME)

tests_gui:
	$(CXX) -Wall -Wextra -std=c++20 --coverage $(CPPFLAGS) $(GUI_TESTS_SRC) -o unit_tests_gui $(GUI_LIBS) -lcriterion
	./unit_tests_gui

tests_ai:
	@which python3 > /dev/null 2>&1 || (echo "python3 not found" && exit 1)
	cd $(CURDIR) && python3 -m pytest Tests/ai/ -v

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_OBJ) $(GUI_OBJ) $(TEST_SERVER_OBJ)

fclean: clean
	rm -f $(SERVER_NAME) $(GUI_NAME) $(AI_NAME) $(AI_TESTS_NAME) $(TEST_SERVER_NAME) unit_tests_gui
	rm -f $(SERVER_OBJ) $(GUI_OBJ)
	rm -f *.gcno *.gcda
	rm -rf .pytest_cache
	find . -type d -name __pycache__ -exec rm -rf {} +

re: fclean all

.PHONY: all zappy_server zappy_gui zappy_ai tests_server tests_gui tests_ai clean fclean re
