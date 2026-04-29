CROSS_COMPILE ?= aarch64-linux-gnu-
CC := $(CROSS_COMPILE)gcc
LD := $(CROSS_COMPILE)ld
OBJCOPY := $(CROSS_COMPILE)objcopy
NM := $(CROSS_COMPILE)nm

BUILD_DIR := build
TARGET := $(BUILD_DIR)/tee-monitor

CFLAGS := -Wall -Wextra -O2 -ffreestanding -fno-pic -fno-stack-protector -mgeneral-regs-only
CFLAGS += -I. -Idrivers -Icommon -Icrypto
ASFLAGS := -Wall -ffreestanding
LDFLAGS := -T linker.ld -Map=$(TARGET).map --build-id=none

MONITOR_OBJS := \
	$(BUILD_DIR)/entry.o \
	$(BUILD_DIR)/switcher.o \
	$(BUILD_DIR)/FBase_smc.o \
	$(BUILD_DIR)/mt6765_drivers.o \
	$(BUILD_DIR)/mt6765_platform.o \
	$(BUILD_DIR)/mt6765_mmc_bridge.o \
	$(BUILD_DIR)/drivers/mmc.o \
	$(BUILD_DIR)/drivers/sd.o \
	$(BUILD_DIR)/drivers/sleepy.o \
	$(BUILD_DIR)/common/libc.o \
	$(BUILD_DIR)/crypto/hmac-sha256.o

.PHONY: all clean symbols

all: $(TARGET).elf $(TARGET).bin

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: %.S | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(MONITOR_OBJS) linker.ld
	$(LD) $(LDFLAGS) $(MONITOR_OBJS) -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

symbols: $(TARGET).elf
	$(NM) -n $<

clean:
	rm -rf $(BUILD_DIR)
