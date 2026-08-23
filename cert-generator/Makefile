# cert-generator：生成器（算法化构造断言树，对抗器双验收）
# 用法: make                    # 构建 gen
#       make run                # 首攻 d=11（cwd 切到 rsst/code，验证器读 rules）
#       make D=9 run            # 指定度数
# 产物/候选: out/pgen-*（不入库，通过 gitignore 排除见根 .gitignore）
CC      ?= gcc
STD     := -std=c17
CFLAGS  := $(STD) -O2 -Wall -Wextra -Werror
ROOT    := $(abspath ..)
VERIFY  := $(ROOT)/cert-verifier/verify_rv
DISCH   := $(ROOT)/rsst/code/discharge
D       ?= 11

.PHONY: all run clean

all: gen

gen: gen.c
	$(CC) $(CFLAGS) gen.c -o gen

run: gen
	(cd $(ROOT)/rsst/code && $(CURDIR)/gen $(D) $(VERIFY) $(DISCH) $(CURDIR)/out)

clean:
	rm -f gen
