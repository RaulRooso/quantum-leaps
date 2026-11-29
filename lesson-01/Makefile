CC		= arm-none-eabi-gcc
CFLAGS	= -std=c99 -mcpu=cortex-m4 -mthumb -Wall -Wextra -O0 -g

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

clean:
	rm -f main.o