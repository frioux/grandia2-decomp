#include "common.h"

extern void sceMpegCreate(void *);
extern void sceMpegAddCallback(void *, s32, void (*)(void), s32);
extern void func_00278758(void), func_00278760(void), func_00278798(void), func_002787C0(void), func_002787E8(void), func_00278830(void);
extern void func_002783C0(void *);
extern void func_00278AE8(void *, s32, s32, s32, s32, s32);

typedef struct {
    u8 pad[0x48];
} M;

s32 func_00278270(M *m, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    sceMpegCreate(m);
    sceMpegAddCallback(m, 0, func_00278758, 0);
    sceMpegAddCallback(m, 1, func_00278760, 0);
    sceMpegAddCallback(m, 2, func_00278798, 0);
    sceMpegAddCallback(m, 3, func_002787C0, 0);
    sceMpegAddCallback(m, 4, func_002787E8, 0);
    sceMpegAddCallback(m, 5, func_00278830, 0);
    func_002783C0(m);
    func_00278AE8(m + 1, a3, t0, t1, t2, t3);
    return 1;
}
