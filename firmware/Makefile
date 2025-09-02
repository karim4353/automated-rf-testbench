CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m3 -mthumb -Wall -O0 -g
LDFLAGS = -T stm32f1.ld -nostdlib

SRCS = src/main.c src/rf_comm_protocol.c src/measurements.c
OBJS = $(SRCS:.c=.o)

all: firmware.elf

firmware.elf: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) firmware.elf

flash: firmware.elf
	st-flash write firmware.elf 0x8000000

.PHONY: all clean flash