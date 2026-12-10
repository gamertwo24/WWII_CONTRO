
DEBUG_FLAGS = -D__FINAL__=1
LOG_TYPE = -D__USE_PRINTF__

BUILD_FOLDER = $(CURDIR)/../../bin/plugins
OUTPUT_PRX = wwii_control
TARGET = $(BUILD_FOLDER)/prx_final/$(OUTPUT_PRX)
TARGET_ELF = $(BUILD_FOLDER)/elf_final/$(OUTPUT_PRX)

TOOLCHAIN = $(OO_PS4_TOOLCHAIN)
GH_SDK = $(GOLDHEN_SDK)

PROJDIR = source
INTDIR = build

LIBS = -lSceLibcInternal -lGoldHEN_Hook -lkernel -lSceSysmodule

CFLAGS = --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c $(DEBUG_FLAGS) $(LOG_TYPE) -I$(GH_SDK)/include -Iinclude -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include
LDFLAGS = -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x -e _init --eh-frame-hdr -L$(TOOLCHAIN)/lib -L$(GH_SDK)/build $(LIBS)

CC = clang
LD = ld.lld

OBJS = $(INTDIR)/main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	mkdir -p $(BUILD_FOLDER)/prx_final $(BUILD_FOLDER)/elf_final
	$(LD) $(GH_SDK)/build/crtprx.o $(OBJS) -o $(TARGET_ELF).elf $(LDFLAGS)
	$(TOOLCHAIN)/bin/linux/create-fself -in=$(TARGET_ELF).elf -out=$(TARGET_ELF).oelf --lib=$(TARGET).prx --paid 0x3800000000000011

$(INTDIR)/main.o: $(PROJDIR)/main.c
	mkdir -p $(INTDIR)
	$(CC) $(CFLAGS) -I$(GH_SDK)/include -o $@ $<

clean:
	rm -rf $(INTDIR) $(TARGET) $(TARGET_ELF).elf $(TARGET_ELF).oelf

.PHONY: all clean
