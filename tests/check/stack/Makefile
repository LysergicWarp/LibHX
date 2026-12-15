# The checked form: hx_check_stack with the stack run past its end, which ends on the fatal
# error screen with the caller's PC and PR. The picture is the primary font's, so the font is
# named here
HX_SOURCES:= ../main.c ../../exception/enter.sx
HX_STACK_SIZE:= 0x1000
HX_FONT:= unscii8
HX_TEST_FORMS:= checked
HX_TEST_CFLAGS:= -DSTACK
HX_TEST_SCREEN_WIDTH:= 320
HX_TEST_SCREEN_PICTURE:= picture.txt
HX_TEST_SCREEN_BORDER:= 0000
include ../../../build/test.mk
