CC = gcc
CFLAGS = -std=c11 -O2
TARGET = app
SRC = app.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ -lncurses

clean:
	rm -f $(TARGET)
