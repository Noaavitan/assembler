CC = gcc
CFLAGS = -Wall -ansi -pedantic -Iheaders

TARGET = program
SRC = main.c src/preproccessor.c src/proccessor.c src/dynamic_string.c
OBJ = $(SRC:.c=.o)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)