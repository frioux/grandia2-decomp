/* score 2555: the disc saves registers with sq; registers of the masks and loop pointer differ. */
#include "common.h"

/* strcat from newlib (libc/machine/r5900); see THIRD_PARTY.md. */

typedef int ti __attribute__((mode(TI)));

extern char *strcpy(char *, const char *);

#define DETECTNULL(x, m1, m2) (((x) - (m1)) & ~(x) & (m2))

#define DETECTNULL128(x, m1, m2)                                      \
    ({                                                                \
        ti t_;                                                        \
        ti n_;                                                        \
        ti h_;                                                        \
        long r_;                                                      \
        __asm__ volatile("psubb %0, %1, %2" : "=r"(t_) : "r"(x), "r"(m1)); \
        __asm__ volatile("pnor %0, $0, %1" : "=r"(n_) : "r"(x));      \
        __asm__ volatile("pand %0, %0, %1" : "+r"(t_) : "r"(n_));     \
        __asm__ volatile("pand %0, %0, %1" : "+r"(t_) : "r"(m2));     \
        __asm__ volatile("pcpyud %0, %1, %1" : "=r"(h_) : "r"(t_));   \
        __asm__ volatile("or %0, %1, %2" : "=r"(r_) : "r"(h_), "r"(t_)); \
        r_;                                                           \
    })

char *func_0029C1D0(char *s1, const char *s2) {
    char *s = s1;

    if (((long)s1 & 7) == 0) {
        long mask = 0x0101010101010101;
        long high = 0x8080808080808080;

        if (((long)s1 & 0xF) == 0) {
            ti *a = (ti *)s1;
            ti x = *a;
            ti mask2;
            ti high2;

            __asm__ volatile("pcpyld %0, %1, %1" : "=r"(mask2) : "r"(mask));
            __asm__ volatile("pcpyld %0, %1, %1" : "=r"(high2) : "r"(high));
            if (DETECTNULL128(x, mask2, high2) == 0) {
                do {
                    a++;
                } while (DETECTNULL128(*a, mask2, high2) == 0);
            }
            s1 = (char *)a;
        } else {
            long *a = (long *)s1;

            if (DETECTNULL(*a, mask, high) == 0) {
                do {
                    a++;
                } while (DETECTNULL(*a, mask, high) == 0);
            }
            s1 = (char *)a;
        }
    }
    while (*s1) {
        s1++;
    }
    strcpy(s1, s2);
    return s;
}
