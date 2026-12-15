# The form of a build: the plain one, or the checked one, whose code carries the SDK's checks
# (libhxrt's <hx/check.h>). What builds a library and what builds a program both include this.
#
#   HX_CHECKED   1 for the checked form, 0 for the plain one. 0 when it is not set.
#
# It gives:
#   HX_CHECKED_DEFINE   what a source of the checked form is compiled with: HX_CHECKED defined
#                       as 1. Nothing for the plain form, whose command lines are the ones
#                       they would be without this.
HX_CHECKED?= 0

ifeq ($(HX_CHECKED),0)
else ifeq ($(HX_CHECKED),1)
else
  $(error HX_CHECKED is $(HX_CHECKED). It is 0 or 1)
endif

HX_CHECKED_DEFINE:= $(if $(filter 1,$(HX_CHECKED)),-DHX_CHECKED=1)
