ROOT_DIR := ./
OUT_DIR := ./out/

SRCS := $(shell find $(ROOT_DIR) -name '*.c')
TARGET := cacau

CC := clang
CPPFLAGS := -Iinclude
CFLAGS := -Wall -Wextra -std=c17 -O3 -fsanitize=address,undefined
LIBFLAGS := -lm

.PHONY: run
run: $(OUT_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LIBFLAGS) $(SRCS) -o $(TARGET)

$(OUT_DIR):
	mkdir $(OUT_DIR)

.PHONY: clean
clean:
	rm -rf $(OUT_DIR) | rm $(TARGET) 
