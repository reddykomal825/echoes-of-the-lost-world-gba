TARGET := echoes
BUILD := build
SOURCES := src
INCLUDES :=
CFILES := $(foreach dir,$(SOURCES),$(wildcard $(dir)/*.c))
CPPFILES := $(foreach dir,$(SOURCES),$(wildcard $(dir)/*.cpp))
OFILES := $(addprefix $(BUILD)/,$(notdir $(CFILES:.c=.o))) $(addprefix $(BUILD)/,$(notdir $(CPPFILES:.cpp=.o)))
VPATH := $(SOURCES)
PREFIX := arm-none-eabi-
CC := $(PREFIX)gcc
CXX := $(PREFIX)g++
OBJCOPY := $(PREFIX)objcopy
GBAFIX := gbafix
ARCH := -mthumb -mthumb-interwork
CFLAGS := $(ARCH) -O2 -Wall -Wextra -ffunction-sections -fdata-sections
CXXFLAGS := $(CFLAGS) -std=gnu++17 -fno-exceptions -fno-rtti
LDFLAGS := $(ARCH) -specs=gba.specs -Wl,--gc-sections
LIBS :=

.PHONY: all clean
all: $(TARGET).gba

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET).elf: $(OFILES)
	$(CXX) $(LDFLAGS) -Wl,-Map,$(BUILD)/$(TARGET).map $^ $(LIBS) -o $@

$(TARGET).gba: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	$(GBAFIX) $@ -tECHOESWORLD -cECHO

clean:
	rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba
