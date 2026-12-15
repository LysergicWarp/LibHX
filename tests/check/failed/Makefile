# The checked form: a check that holds goes on, and one that fails ends on the fatal error
# screen with its place and its message. The picture is the primary font's, so the font is
# named here
HX_SOURCES:= ../main.c ../fails.c
HX_STACK_SIZE:= 0x1000
HX_FONT:= unscii8
HX_TEST_FORMS:= checked
HX_TEST_CFLAGS:= -DFAILED
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
