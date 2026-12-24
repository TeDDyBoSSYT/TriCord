TARGET      := tcord_sysmodule
BUILD       := build
SOURCES     := source
INCLUDES    :=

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
	arm-none-eabi-gcc $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TARGET).elf: $(OFILES)
	arm-none-eabi-gcc $(OFILES) $(LDFLAGS) $(LIBS) -o $@

$(TARGET).cxi: $(TARGET).elf tcord_sysmodule.rsf
	makerom -f cxi -rsf tcord_sysmodule.rsf -o $@ -elf $<

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).cxi $(TARGET).map
