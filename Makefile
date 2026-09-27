CC = cc
CFLAGS = -g
SRC = test.c strcmp.c
TARGET = codexion
OBJ = $(SRC:.c=.o)

run: $(TARGET)
	clear
	./$(TARGET)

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
