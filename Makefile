TARGET := bin/fancc

SRCS := $(wildcard src/*.c)
OBJS := $(patsubst src/%.c,build/%.o,$(SRCS))

UCPP_SRCS := vendored/ucpp/mem.c \
			 vendored/ucpp/nhash.c \
			 vendored/ucpp/cpp.c \
			 vendored/ucpp/lexer.c \
			 vendored/ucpp/assert.c \
			 vendored/ucpp/macro.c \
			 vendored/ucpp/eval.c
UCPP_OBJS := $(patsubst vendored/ucpp/%.c,build/ucpp/%.o,$(UCPP_SRCS))

ALL_OBJS := $(OBJS) $(UCPP_OBJS)

# GNU C
CC      := cc
CFLAGS  := -std=c99 -O2 -Wall -Wextra -Werror=pedantic \
		   -Werror=implicit-function-declaration -Werror=return-type \
		   -Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion \
		   -Wstrict-prototypes -Wold-style-definition -Wmissing-prototypes \
		   -Wundef -Wformat=2 -Wno-format-nonliteral -Isrc -Ivendored -DUCPP_CONFIG -DNO_UCPP_ERROR_FUNCTIONS
LDFLAGS :=

UCPP_CFLAGS := -std=c99 -O3 -DUCPP_CONFIG -DNO_UCPP_ERROR_FUNCTIONS -DMEM_CHECK -Ivendored/ucpp

.PHONY: all ucpp clean

all: $(TARGET)

$(TARGET): $(ALL_OBJS) | $(dir $(TARGET))
	$(CC) $(LDFLAGS) $(ALL_OBJS) -o $(TARGET)

ucpp: $(UCPP_OBJS)

build/ucpp/%.o: vendored/ucpp/%.c | build/ucpp
	$(CC) $(UCPP_CFLAGS) -c $< -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build build/ucpp $(dir $(TARGET)):
	@mkdir -p $@

clean:
	rm -rf build/ bin/
