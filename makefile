
CC = g++
CFLAGS = -std=c++17 -O2
TARGET = app
SRC = app.cpp creature_list.cpp console/prompt.cpp console/ResizeHandler.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ -lncurses

clean:
	rm -f $(TARGET)
