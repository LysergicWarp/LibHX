# Builds libhxrt.a into HX_OUT, a folder of the program that builds it.
# make headers checks each public header alone, and takes no HX_OUT.
include ../build/flags.mk

HX_LIB_SOURCES:= \
	abort.sx \
	cart.c \
	exception.sx \
	fatal.c \
	fatal_entry.sx \
	memcmp.c \
	memcpy.c \
	memmove.c \
	memset.c \
	start.sx

# What the checked form alone has
ifeq ($(HX_CHECKED),1)
HX_LIB_SOURCES+= check.sx check_argument.sx check_here.sx
endif

# The library's headers and the register maps
HX_LIB_INCLUDES:= -Iinclude -I../hw/include

include ../build/library.mk
