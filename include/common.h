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

/* Keeps the scheduler from moving code across this point. A matching device
 * for the few places where no plain source has been found to order it so. */
#define SCHED_BARRIER() __asm__("")

/* For a file that begins in the middle of an original one. The compiler numbers
 * a file's string literals, and which registers the addresses of globals get
 * can depend on the numbers. Before the first function,
 *   NUMBER_STRINGS(STRINGS_10("a") STRINGS_1("b"))
 * makes the numbers start at 11; nothing of it reaches the object
 * (tools/fast/g2fix.h). Each piece needs a name of its own. */
#define STRINGS_1(name) string_before("@before " name);
#define STRINGS_2(name) STRINGS_1(name "0") STRINGS_1(name "1")
#define STRINGS_5(name) STRINGS_2(name "2") STRINGS_2(name "3") STRINGS_1(name "4")
#define STRINGS_10(name) STRINGS_5(name "5") STRINGS_5(name "6")
#define STRINGS_50(name) STRINGS_10(name "a") STRINGS_10(name "b") STRINGS_10(name "c") STRINGS_10(name "d") STRINGS_10(name "e")
#define NUMBER_STRINGS(strings) \
    extern void string_before(const char *); \
    extern __inline__ void strings_before(void) { strings }

#endif
