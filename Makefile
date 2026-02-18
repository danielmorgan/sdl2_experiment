CC     = gcc
CFLAGS = -Wall -Wextra $(shell pkg-config --cflags sdl2)
LIBS   = $(shell pkg-config --libs sdl2)

SRC = src/main.c
OUT = my_program

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) -g $(LIBS) -lm

clean:
	rm -f $(OUT)
