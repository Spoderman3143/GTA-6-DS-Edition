TARGET := GTA6DS
BUILD := build
SOURCES := source
INCLUDES := include

ARCH := -mthumb -mthumb-interwork

CFLAGS := -g -Wall -O2 \
    -mcpu=arm946e-s -mtune=arm946e-s \
    $(ARCH)

CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions

ASFLAGS := -g $(ARCH)
LDFLAGS = -specs=ds_arm9.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)

LIBS := -lnds9

include $(DEVKITPRO)/libnds/makefile
