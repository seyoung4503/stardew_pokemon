CC = clang
OBJC = clang

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -Isrc
OBJCFLAGS = -fobjc-arc -Wall -Wextra -O2 -Isrc
FRAMEWORKS = -framework Cocoa -framework CoreGraphics -framework QuartzCore -framework AudioToolbox

# Source files
SRC_C = src/core/memory.c \
        src/rendering/renderer.c \
        src/rendering/sprites.c \
        src/world/tilemap.c \
        src/world/camera.c \
        src/world/farm_map.c \
        src/entities/player.c \
        src/entities/crop.c \
        src/entities/npc.c \
        src/systems/input.c \
        src/systems/inventory.c \
        src/systems/farming.c \
        src/systems/time_system.c \
        src/systems/save.c \
        src/systems/shop.c \
        src/systems/battle.c \
        src/ui/font.c \
        src/game.c

SRC_M = src/platform/platform_macos.m \
        src/platform/audio.m

# Object files
OBJ_C = $(SRC_C:.c=.o)
OBJ_M = $(SRC_M:.m=.o)
OBJ = $(OBJ_C) $(OBJ_M)

TARGET = farm_game

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(FRAMEWORKS) -o $(TARGET)
	@echo "Build complete: ./$(TARGET)"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.m
	$(OBJC) $(OBJCFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
	@echo "Clean complete."

run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -O0 -DDEBUG -Isrc
debug: OBJCFLAGS = -fobjc-arc -Wall -Wextra -g -O0 -DDEBUG -Isrc
debug: clean $(TARGET)
	@echo "Debug build complete."
