# Builds lib315.a into HX_OUT, a folder of the program that builds it.
# make headers checks each public header alone, and takes no HX_OUT.
include ../build/flags.mk

HX_LIB_SOURCES:= \
	vdp2.c

# The library's headers, the runtime's for its checks, and the register maps
HX_LIB_INCLUDES:= -Iinclude -I../libhxrt/include -I../hw/include

include ../build/library.mk
