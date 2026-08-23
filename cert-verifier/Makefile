# cert-verifier —— 对抗库（discharge.c 语义解耦）
# 构建：make  （默认 go build 库 + 运行 test）
CC      ?= gcc
STD     := -std=c17
WARN    := -Wall -Wextra -Werror
CFLAGS  := $(STD) $(WARN) -O2 -Isrc

OBJS    := build/rsst_verify.o
LIB     := build/librsst_verify.a

.PHONY: all lib test clean golden

all: lib test

lib: $(LIB)

$(LIB): $(OBJS)
	ar rcs $@ $^

build/rsst_verify.o: rsst_verify.c rsst_verify.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

test: $(LIB) test_axis.c
	$(CC) $(CFLAGS) -Isrc test_axis.c $(LIB) -o build/test_axis
	./build/test_axis

verify: $(LIB) verify_main.c
	$(CC) $(CFLAGS) -Isrc verify_main.c $(LIB) -o build/verify
	./build/verify ../rsst/code/present11 --conf ../rsst/code/unavoidable.conf --rules ../rsst/code/rules; true

clean:
	rm -rf build
