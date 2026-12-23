CC     ?= cc
CFLAGS += -Wall -Wextra -Wno-unused-parameter -std=c99 -I.

test: test_caps_message
	./test_caps_message

test_caps_message: test_caps_message.c ../caps_message.c ../caps_message.h quantum.h
	$(CC) $(CFLAGS) -o $@ test_caps_message.c ../caps_message.c

clean:
	rm -f test_caps_message

.PHONY: test clean
