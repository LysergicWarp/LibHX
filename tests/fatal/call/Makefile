# hx_fatal by a call, with every register at a known value: the message and the registers as
# they are at the call, with no vector. The picture is the primary font's, so the font is named
# here
HX_SOURCES:= ../main.c ../call.sx
HX_FONT:= unscii8
HX_TEST_CFLAGS:= -DCALL
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
