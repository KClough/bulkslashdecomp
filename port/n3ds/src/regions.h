/* The parts of the Saturn's memory that are used: all others would only take up the 3DS's */
#ifndef REGIONS_H
#define REGIONS_H
#include "memory.h"
static const struct { u32 at, size; } regions[] = {
    { 0x00000000, 0x4000 },                 /* the BIOS's: some read a little through empty pointers */
    { 0x00200000, 0x100000 },               /* the low RAM */
    { 0x01000000, 0x1000 },                 /* what wakes the other SH-2 */
    { 0x05A00000, 0x80000 },                /* sound */
    { 0x05C00000, 0xC0000 },                /* VDP1: commands and pictures, its frame buffer */
    { 0x05D00000, 0x1000 },
    { 0x05E00000, 0x80000 },                /* VDP2 */
    { 0x05F00000, 0x1000 },
    { 0x05F80000, 0x1000 },
    { 0x06000000, 0x100000 },               /* the high RAM */
    { 0x07900000, 0x40000 },                /* ours from here on: SGL's lists */
    { 0x07A00000, 0x1000 },                 /* the pads */
    { 0x07AF0000, 0x20000 },                /* the stack, the BIOS's table of routines */
    { 0x07D00000, 0x4000 },                 /* texts that translate.py puts there */
    { 0x07FFF000, 0x1000 },                 /* the SH-2's own registers */
};
#endif
