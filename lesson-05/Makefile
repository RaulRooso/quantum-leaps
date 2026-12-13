TARGET  = project
SRC     = main.c startup.c
OBJ     = $(SRC:%.c=build/%.o)

CC      = arm-none-eabi-gcc
SIZE    = arm-none-eabi-size
CFLAGS  = -std=c99 -mcpu=cortex-m4 -mthumb -Wall -Wextra -O0 -g
LDFLAGS = -T tm4c123.ld -nostartfiles -Wl,-Map=build/$(TARGET).map

all: build/$(TARGET).elf

build/%.o: %.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/$(TARGET).elf: $(OBJ) tm4c123.ld
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $@
	$(SIZE) $@

build:
	mkdir -p build

clean:
	rm -rf build

.PHONY: all clean