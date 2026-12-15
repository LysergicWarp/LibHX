# check/math built without optimisation: the functions of libhxmath's headers give the same
# results, and the checked form still has a failed check's place in the function that made
# the call
HX_SOURCES:= ../math.c ../catch.sx
HX_TEST_CFLAGS:= -O0
include ../../../build/test.mk
