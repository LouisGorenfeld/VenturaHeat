# Compiler
#CC = i586-pc-msdosdjgpp-gcc
CC = i586-pc-msdosdjgpp-g++ -march=i486 -mtune=i486
CFLAGS_DBG = -O0 -g
CFLAGS_PROF = -pg -g -O3
CFLAGS_PROD = -O2 -funroll-loops
CFLAGS = -fpermissive
STRIP = i586-pc-msdosdjgpp-strip

SRC_DIR = src
CDATA_DIR = src/data
BUILD_DIR = build
DOS_DIR ?= C:\DEV\VenturaHeat
# Enable long filenames before changing into the project directory.
DOSBOX_PROJECT = dosbox-x -c 'c:' -c 'ver set 7 1' -c 'cd $(DOS_DIR)'

TARGET = $(BUILD_DIR)/vheat.exe
DOS_TARGET = $(subst /,\,$(TARGET))
SRCS = $(wildcard $(addsuffix /*.c,$(SRC_DIR))) \
       $(wildcard $(addsuffix /*.cpp,$(SRC_DIR))) \
       $(wildcard $(addsuffix /*.c,$(CDATA_DIR)))
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $(CFLAGS_DBG) -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR) && mkdir -p $(BUILD_DIR)/data

run: $(TARGET)
	$(DOSBOX_PROJECT) -c '$(DOS_TARGET)'

debug: $(TARGET)
	$(DOSBOX_PROJECT) -c 'gdb -ex run $(DOS_TARGET)'

prof: $(TARGET)
	$(DOSBOX_PROJECT) -c 'gprof $(DOS_TARGET) > gprof.out'

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run debug prof clean

