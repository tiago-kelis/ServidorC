CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude $(shell mysql_config --cflags)
LDFLAGS = $(shell mysql_config --libs)

SRC     = src/main.c src/db.c
TARGET  = crud_server

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
