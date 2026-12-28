# Makefile för SonicFusionSaturn (Jo Engine + SGL + Z-Treme)
TARGET = SonicFusionSaturn

# Sökväg till Jo Engine i Docker-containern (/jo_engine)
JO_ENGINE_DIR = /jo_engine
SGL_DIR = $(JO_ENGINE_DIR)/Compiler/COMMON

# Källkodsfiler i din nya sammanslagna motor
SRCS = \
	src/main.c \
	src/physics/player.c \
	src/camera/camera.c \
	src/render/stage_render.c

OBJS = $(SRCS:.c=.o)

# SH-2 GCC Kompilator & Flaggor för Sega Saturn
CC = sh-elf-gcc
OBJCOPY = sh-elf-objcopy
LD = sh-elf-ld

CFLAGS = -m2 -O2 -Wall -Wextra \
	-I$(JO_ENGINE_DIR)/jo \
	-I$(SGL_DIR)/INC \
	-Isrc \
	-Ireference/z_treme \
	-DJO_COMPILE_WITH_3D_SUPPORT

LDFLAGS = -m2 -nostartfiles -Wl,-T$(SGL_DIR)/LD/sgl.ld \
	-L$(JO_ENGINE_DIR)/jo -ljo \
	-L$(SGL_DIR)/LIB -lsgl

all: $(TARGET).cue

$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(TARGET).cue: $(TARGET).bin
	@echo "FILE \"$(TARGET).bin\" BINARY" > $(TARGET).cue
	@echo "  TRACK 01 MODE1/2352" >> $(TARGET).cue
	@echo "    INDEX 01 00:00:00" >> $(TARGET).cue

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).cue
