# Сборка игры. Требуется raylib 5.x и gcc.
#
#   make         сборка с оптимизацией
#   make run     собрать и запустить
#   make debug   отладочная сборка (-O0 -g3)
#   make clean   удалить артефакты

CC      ?= gcc
OPT     ?= -O2
CFLAGS  := -std=c11 $(OPT) -Wall -Wextra -Isrc
LDLIBS  := -lraylib -lm -lpthread -ldl -lrt -lGL -lX11

SRC_DIR := src
BUILD   := build
TARGET  := cube

SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(BUILD)/%.o,$(SOURCES))
DEPS    := $(OBJECTS:.o=.d)

.PHONY: all run debug clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDLIBS)

$(BUILD)/%.o: $(SRC_DIR)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	./$(TARGET)

# Пересобираем всё с нуля другим уровнем оптимизации:
# иначе объектные файлы от предыдущей сборки не перезапишутся.
debug:
	$(MAKE) OPT="-g3 -O0" clean all

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(DEPS)
