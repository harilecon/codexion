CC = cc
CFLAGS = -g -pthread 
SRC = main.c routine.c utils.c utils2.c sheduler.c
TARGET = codexion
ARGS ?=
OBJ = $(SRC:.c=.o)

run: $(TARGET)
	clear
	./$(TARGET) $(ARGS)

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
