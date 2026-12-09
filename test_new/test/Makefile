CC = cc
CFLAGS = -g -pthread -Wall -Wextra -Werror
SRC = main.c init.c routine.c actions.c state.c sheduler.c monitor.c \
	parsing.c utils.c utils2.c utils3.c
TARGET = codexion
ARGS ?=
OBJ = $(SRC:.c=.o)

run: $(TARGET)
	./$(TARGET) $(ARGS)

leak: all
	valgrind --leak-check=full ./$(TARGET) $(ARGS)

all: $(TARGET)

install: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(TARGET)

re: fclean all

.PHONY: all clean fclean re run leak install
