CC = cc
CFLAGS = -pthread -Wall -Wextra -Werror
SRC = main.c init.c routine.c actions.c state.c sheduler.c priority.c monitor.c \
	parsing.c parsing1.c utils.c utils2.c
NAME = codexion
ARGS ?=
OBJ = $(SRC:.c=.o)

run: $(NAME)
	./$(NAME) $(ARGS)

leak: all
	valgrind --leak-check=full ./$(NAME) $(ARGS)

all: $(NAME)

install: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re run leak install
