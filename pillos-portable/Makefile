# PillOS bare-metal Makefile (reference/template)
# This is a starting point for bare-metal builds. For most boards, use PlatformIO:
#   pio run -e bluepill_f103
#
# Example (arm-none-eabi, STM32F103):
#   make CC=arm-none-eabi-gcc PORT=stm32f103 BOARD=PILLOS_BOARD_BLUEPILL_F103 \
#        CFLAGS_MCU="-mcpu=cortex-m3 -mthumb" all

CC      ?= arm-none-eabi-gcc
PORT    ?= stm32f103
BOARD   ?= PILLOS_BOARD_BLUEPILL_F103
TARGET  ?= pillos_$(PORT)

CFLAGS_MCU ?= -mcpu=cortex-m3 -mthumb
CFLAGS  ?= $(CFLAGS_MCU) -Os -Wall -Wextra -ffunction-sections -fdata-sections \
           -Iinclude -Iboards -I. -D$(BOARD)
LDFLAGS ?= $(CFLAGS_MCU) -Wl,--gc-sections

SRCS = src/pillos.c src/main.c ports/$(PORT)/hal_$(PORT).c
OBJS = $(SRCS:.c=.o)

all: $(TARGET).elf

$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).hex

size: $(TARGET).elf
	arm-none-eabi-size $<

.PHONY: all clean size
