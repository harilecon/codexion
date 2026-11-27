CC = cc
CFLAGS = -g -pthread -Wall -Wextra -Werror
SRC = main.c routine.c utils.c
TARGET = codexion
ARGS ?=
OBJ = $(SRC:.c=.o)



run: $(TARGET)
	./$(TARGET) $(ARGS)

leak: all
	valgrind ./$(TARGET) $(ARGS)


all: $(TARGET)


install: $(TARGET)


$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(TARGET)

.PHONY: all clean fclean run
