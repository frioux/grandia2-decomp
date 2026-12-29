#include "common.h"

void pvrUnpackColor16(u16 c, u8 *r, u8 *g, u8 *b, u8 *a, u8 format) {
    switch (format) {
    case 0:
        *a = (c & 0x8000) >> 8;
        *r = (c & 0x7C00) >> 7;
        *g = (c & 0x3E0) >> 2;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 7;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    case 1:
        *a = 0x80;
        *r = (c & 0xF800) >> 8;
        *g = (c & 0x7E0) >> 3;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 3;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    case 2:
        *a = (c & 0xF000) >> 9;
        if (*a != 0) {
            *a += 8;
        }
        *r = (c & 0xF00) >> 4;
        *g = c & 0xF0;
        *b = c << 4;
        if (*r != 0) {
            *r += 0xF;
        }
        if (*g != 0) {
            *g += 0xF;
        }
        if (*b != 0) {
            *b += 0xF;
        }
        break;
    case 5:
        *a = 0x80;
        *r = (c & 0x7C00) >> 7;
        *g = (c & 0x3E0) >> 2;
        *b = c << 3;
        if (*r != 0) {
            *r += 7;
        }
        if (*g != 0) {
            *g += 7;
        }
        if (*b != 0) {
            *b += 7;
        }
        break;
    }
}
