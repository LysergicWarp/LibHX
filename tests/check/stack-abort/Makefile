# The checked form: abort with the stack run past its end. The fatal error screen has its line
# about the stack, whatever the way in. The picture is the primary font's, so the font is named
# here
HX_SOURCES:= ../main.c
HX_STACK_SIZE:= 0x1000
HX_FONT:= unscii8
HX_TEST_FORMS:= checked
HX_TEST_CFLAGS:= -DABORT
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
