# ==========================================================================
#  BCU firmware — STM32F103C8 + libopencm3
#
#  make            compila build/bcu.elf
#  make flash      compila y flashea por ST-LINK (SWD)
#  make blink      compila la prueba de LED
#  make flash-blink
#  make clean
#
#  Si el micro es un clon (CKS32/CS32) y OpenOCD dice "UNEXPECTED idcode":
#      make flash CLONE=1
# ==========================================================================

OPENCM3_DIR := libopencm3
BUILD       := build

PREFIX  := arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size

ARCH    := -mcpu=cortex-m3 -mthumb -msoft-float
CFLAGS  := $(ARCH) -DSTM32F1 -std=c11 -Os -g3 -Wall -Wextra -Wshadow \
           -ffunction-sections -fdata-sections \
           -I$(OPENCM3_DIR)/include
LDFLAGS  = $(ARCH) -T stm32f103c8.ld -L$(OPENCM3_DIR)/lib -nostartfiles \
           -Wl,--gc-sections -Wl,-Map=$(@:.elf=.map) \
           --specs=nano.specs --specs=nosys.specs \
           -Wl,--no-warn-rwx-segments -Wl,--no-warnings
LDLIBS  := -lopencm3_stm32f1 -Wl,--start-group -lc -lgcc -lm -lnosys -Wl,--end-group

SRCS := src/main.c src/oled.c
OBJS := $(SRCS:src/%.c=$(BUILD)/%.o)

LIBOPENCM3 := $(OPENCM3_DIR)/lib/libopencm3_stm32f1.a

# ---- OpenOCD ---------------------------------------------------------------
OOCD := openocd -f interface/stlink.cfg
ifeq ($(CLONE),1)
OOCD += -c "set CPUTAPID 0"
endif
OOCD += -f target/stm32f1x.cfg

# ---- Reglas ----------------------------------------------------------------
.PHONY: all flash blink flash-blink clean distclean

all: $(BUILD)/bcu.elf

$(LIBOPENCM3):
	$(MAKE) -C $(OPENCM3_DIR) TARGETS=stm32/f1

$(BUILD)/%.o: src/%.c | $(BUILD) $(LIBOPENCM3)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/bcu.elf: $(OBJS) $(LIBOPENCM3)
	$(CC) $(LDFLAGS) -u _printf_float $(OBJS) $(LDLIBS) -o $@
	$(SIZE) $@

$(BUILD)/blink.elf: bringup/parpadeo.c $(LIBOPENCM3) | $(BUILD)
	$(CC) $(CFLAGS) $(LDFLAGS) $< $(LDLIBS) -o $@
	$(SIZE) $@

blink: $(BUILD)/blink.elf

flash: $(BUILD)/bcu.elf
	$(OOCD) -c "program $< verify reset exit"

flash-blink: $(BUILD)/blink.elf
	$(OOCD) -c "program $< verify reset exit"

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)

distclean: clean
	$(MAKE) -C $(OPENCM3_DIR) clean
