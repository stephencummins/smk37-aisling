/* SPDX-License-Identifier: GPL-3.0-only */
/* (RUN4 CTL) the firmware's toolchain has no C library headers: the one the SDK's run4ctl.c asks for, as far as it
 * uses it. memset is libc.c's (main.c). Only the device build reads this (tools/build.py); the host has its own */
#ifndef AISLING_RUN4_STRING_H
#define AISLING_RUN4_STRING_H
#include <stddef.h>
void *memset(void *d, int c, size_t n);
#endif
