TARGET      := tcord_sysmodule
BUILD       := build
SOURCES     := source
INCLUDES    :=

DEVKITARM   ?= /opt/devkitpro/devkitARM
PREFIX      := $(DEVKITARM)/bin/arm-none-eabi-

CC          := $(PREFIX)gcc
AS          := $(PREFIX)as
LD          := $(PREFIX)gcc

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS      := -g -Wall -O2 -mword-relocations -ffunction-sections $(ARCH) -D__3DS__
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS     := -g $(ARCH) -D__3DS__
LDFLAGS     := -specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(TARGET).map

LIBS        := -lctru -lm

CFILES      := $(wildcard $(SOURCES)/*.c)
OFILES      := $(CFILES:$(SOURCES)/%.c=$(BUILD)/%.o)

.PHONY: all clean

all: $(TARGET).cxi

$(BUILD)/%.o: $(SOURCES)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TARGET).elf: $(OFILES)
	$(LD) $(OFILES) $(LDFLAGS) $(LIBS) -o $@

$(TARGET).cxi: $(TARGET).elf tcord_sysmodule.rsf
	makerom -f cxi -rsf tcord_sysmodule.rsf -o $@ -elf $<

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).cxi $(TARGET).map
