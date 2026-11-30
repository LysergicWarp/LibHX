# hx_fatal_with from a screen with much of VDP2 set, with null registers: a mosaic, a window, a
# scroll, a colour offset, colour calculation and the colour RAM's mode among it. None of it
# shows in the picture
HX_SOURCES:= ../main.c
HX_FONT:= unscii8
HX_TEST_CFLAGS:= -DDIRTY
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
