# A trap taken with r15 at 3 past a multiple of 4: the CPU address error's vector, for the
# SH-2's own two stores, and the message's two lines for it
HX_SOURCES:= ../main.c ../enter.sx
HX_FONT:= unscii8
HX_TEST_CFLAGS:= -DTHREE
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
