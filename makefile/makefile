C = arm-none-eabi-gcc -c -g -Wall -mcpu=cortex-m4 -mthumb -std=gnu11 -I../inc -I../kernel/inc
L = arm-none-eabi-ld -Map=final.map -T ../linker/stm32f401re_ls.ld
A = arm-none-eabi-as -mcpu=cortex-m4 -mthumb

SRCS = $(wildcard *.c ../src/*.c ../startup/*.c ../app/*.c ../kernel/src/*.c)
ASMS = $(wildcard ../kernel/src/*.s)
OBJS = $(SRCS:.c=.o) $(ASMS:.s=_asm.o)

all:final.elf

%.o:%.c
	$(C) $^ -o $@

%_asm.o:%.s
	$(A) $^ -o $@

final.elf:$(OBJS)
	$(L) $^ -o $@

clean:
	rm -rf $(OBJS) *.elf *.map

load:
	openocd -f /usr/share/openocd/scripts/board/st_nucleo_f4.cfg
