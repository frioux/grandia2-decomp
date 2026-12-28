/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
#define REG(x) (*(u32 *)&(x))
#define D1_CHCR (*(volatile u32 *)0x10009000)
#define D1_MADR (*(volatile u32 *)0x10009010)
#define D1_QWC (*(volatile u32 *)0x10009020)
#define D1_TADR (*(volatile u32 *)0x10009030)
#define D2_CHCR (*(volatile u32 *)0x1000A000)
#define D2_MADR (*(volatile u32 *)0x1000A010)
#define D2_QWC (*(volatile u32 *)0x1000A020)
#define D2_TADR (*(volatile u32 *)0x1000A030)
#define VIF1_STAT (*(volatile u32 *)0x10003C00)
#define GIF_STAT (*(volatile u32 *)0x10003020)
#define CFC2_VI29(x) __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(x))
s32 printf(const char *, ...);
extern char D_003FF810[];
extern char D_003FF840[];
extern char D_003FF850[];
extern char D_003FF860[];
extern char D_003FF870[];
extern char D_003FF880[];
extern char D_003FF890[];
extern char D_003FF8A0[];
extern char D_003FF8B0[];
extern char D_003FF8C0[];
extern char D_003FF8D8[];
extern char D_003FF8F0[];
extern char D_003FF920[];
extern char D_003FF950[];
extern char D_003FF978[];
#define DUMP \
    { \
        printf(D_003FF840, D1_CHCR); \
        printf(D_003FF850, D1_TADR); \
        printf(D_003FF860, D1_MADR); \
        printf(D_003FF870, D1_QWC); \
        printf(D_003FF880, D2_CHCR); \
        printf(D_003FF890, D2_TADR); \
        printf(D_003FF8A0, D2_MADR); \
        printf(D_003FF8B0, D2_QWC); \
        printf(D_003FF8C0, VIF1_STAT); \
        printf(D_003FF8D8, GIF_STAT); \
    }

s32 sceGsSyncPath(s32 mode, s32 timeout) {
    u32 cnt;
    u32 stat;
    s32 ret;

    cnt = 0;
    if (mode == 0) {
        while (D1_CHCR & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(D_003FF810);
                DUMP
                return -1;
            }
        }
        while (D2_CHCR & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(D_003FF8F0);
                DUMP
                return -1;
            }
        }
        while (VIF1_STAT & 0x1F000003) {
            if (cnt++ > 0x1000000) {
                printf(D_003FF920);
                DUMP
                return -1;
            }
        }
        CFC2_VI29(stat);
        while (stat & 0x100) {
            if (cnt++ > 0x1000000) {
                printf(D_003FF950);
                DUMP
                return -1;
            }
            CFC2_VI29(stat);
        }
        while (GIF_STAT & 0xC00) {
            if (cnt++ > 0x1000000) {
                printf(D_003FF978);
                DUMP
                return -1;
            }
        }
        return 0;
    }
    ret = 0;
    if (D1_CHCR & 0x100) {
        ret |= 1;
    }
    if (D2_CHCR & 0x100) {
        ret |= 2;
    }
    if (VIF1_STAT & 0x1F000003) {
        ret |= 4;
    }
    CFC2_VI29(stat);
    if (stat & 0x100) {
        ret |= 8;
    }
    if (GIF_STAT & 0xC00) {
        ret |= 0x10;
    }
    return ret;
}
