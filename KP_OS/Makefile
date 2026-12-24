CC = gcc
CFLAGS = -Wall -Wextra -O2
SRC = main.c yaml_parser.c dag_check.c scheduler.c
OBJ = $(SRC:.c=.o)
TARGET = dag_scheduler

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
