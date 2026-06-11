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
CPPFLAGS = -I./include

SERVER_NAME	=	zappy_server
SERVER_SRC	=	src/server/main.cpp 		\
				src/server/socket.cpp		\
				src/parsing/parsing.cpp		\
				src/Utils/help.cpp

SERVER_OBJ	=	$(SERVER_SRC:.cpp=.o)

GUI_NAME = zappy_gui
GUI_LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
GUI_SRC  = src/gui/main.cpp 						\
           src/gui/Application.cpp 					\
           src/gui/core/Core.cpp 					\
           src/gui/network/NetworkClient.cpp 		\
           src/gui/protocol/ProtocolManager.cpp 	\
           src/gui/graphics/RaylibRenderer.cpp

GUI_OBJ  = $(GUI_SRC:.cpp=.o)

GUI_TESTS_SRC = src/gui/tests/test_NetworkClient.cpp \
                src/gui/tests/test_ProtocolManager.cpp \
                src/gui/Application.cpp \
                src/gui/core/Core.cpp \
                src/gui/network/NetworkClient.cpp \
                src/gui/protocol/ProtocolManager.cpp \
                src/gui/graphics/RaylibRenderer.cpp

AI_NAME = zappy_ai

TEST_NAME	=	tests/ParsingServer/tests
TEST_SRC	=	tests/ParsingServer/tests.cpp \
				src/parsing/parsing.cpp		\
				src/Utils/help.cpp

TEST_OBJ	=	$(TEST_SRC:.cpp=.o)

all: zappy_server zappy_gui zappy_ai

zappy_server:	$(SERVER_OBJ)
	$(CXX) $(SERVER_OBJ) -o $(SERVER_NAME) $(CXXFLAGS)

zappy_gui: $(GUI_OBJ)
	$(CXX) $(GUI_OBJ) -o $(GUI_NAME) $(CXXFLAGS) $(GUI_LIBS)

zappy_ai:
	@which python3 > /dev/null 2>&1 || (echo "python3 not found" && exit 1)
	@echo '#!/bin/sh' > $(AI_NAME)
	@echo 'exec python3 $(CURDIR)/src/ai/main.py "$$@"' >> $(AI_NAME)
	chmod +x $(AI_NAME)

test:	$(TEST_OBJ)
	$(CXX) $(TEST_OBJ) -o $(TEST_NAME) $(CXXFLAGS) -lcriterion

tests_gui:
	$(CXX) -Wall -Wextra -std=c++20 --coverage $(CPPFLAGS) $(GUI_TESTS_SRC) -o unit_tests_gui $(GUI_LIBS) -lcriterion
	./unit_tests_gui

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(SERVER_OBJ) $(GUI_OBJ) $(TEST_OBJ)

fclean: clean
	rm -f $(SERVER_NAME) $(GUI_NAME) $(AI_NAME) $(TEST_NAME) unit_tests_gui
	rm -f $(SERVER_OBJ) $(GUI_OBJ)
	rm -f *.gcno *.gcda

re: fclean all

.PHONY: all zappy_server zappy_gui zappy_ai tests_gui clean fclean re
