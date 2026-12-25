#ifndef COMMON_H
#define COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef unsigned long u64;
typedef float f32;
typedef int s128 __attribute__((mode(TI)));    /* 128 bits, as sq stores */

#define NULL ((void *)0)

/* Put after a call in last position that the disc makes with `jal`: without
 * it the compiler jumps. */
#define NO_TAIL_CALL() __asm__("")

#endif
