TARGET = graph_viz

CC = gcc
CFLAGS = -Wall -Wextra -O2

SRCS = main.c algorytmy.c
OBJS = $(SRCS:.c=.o)
HEADERS = algorytmy.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) -lm

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@


test: $(TARGET)
	@chmod +x run_tests.sh
	./run_tests.sh

clean:
	rm -f $(OBJS) $(TARGET) test_graf_*.txt wynik_test_*.txt wynik_test_*.bin

.PHONY: all test clean