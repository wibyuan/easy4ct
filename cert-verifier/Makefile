# cert-verifier：对抗库（discharge.c 逐字节语义 + 最小 API 解耦入口）
# 用法: make            # 构建 verify_rv（CLI 驱动，行为与原版 discharge 相同）
#       make check      # 对 present7-11 跑黑盒回归（须在 rsst/code 下执行）
CC      ?= gcc
STD := -std=c17     # 现代 C；逻辑语义与原版一致（源码已从 K&R 原型化，见 commit 说明）
CFLAGS  := $(STD) -O2

.PHONY: all check clean

all: verify_rv

rv_discharge.o: rv_discharge.c
	$(CC) $(CFLAGS) -c rv_discharge.c -o rv_discharge.o

verify_rv: rv_discharge.o
	$(CC) -O2 rv_discharge.o -o verify_rv

check: verify_rv
	cd "$(abspath ../rsst/code)" && exec 9>.gen.lock && flock -n 9 && \
	for f in present7 present8 present9 present10 present11; do \
	  "$(abspath verify_rv)" "$$f" || exit $$?; \
	done

clean:
	rm -f rv_discharge.o verify_rv
