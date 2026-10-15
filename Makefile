CC = cc
CFLAGS = -g
SRC = main.c strcmp.c
TARGET = codexion
ARGS ?=
OBJ = $(SRC:.c=.o)

run: $(TARGET)
	clear
	./$(TARGET) $(ARGS)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(TARGET)

.PHONY: all clean fclean run
