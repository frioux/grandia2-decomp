#include "common.h"

typedef struct Player00114E50 Player00114E50;

typedef struct {
    u8 pad0[0x14];
    void (*destroy)(Player00114E50 *);
    u8 pad18[4];
    void (*stop)(Player00114E50 *);
    s32 (*getStatus)(Player00114E50 *);
} PlayerFuncs00114E50;

struct Player00114E50 {
    PlayerFuncs00114E50 *funcs;
};

extern s32 D_00161894;
extern Player00114E50 *D_00161898;
extern void *D_0016CB9C;
extern void func_0010F570(void *);

void func_00114ED8(void) {
    s32 status;

    if (D_00161894 != 0) {
        (*(void (**)(void))0x1015F8)();
        (*(void (**)(void))0x10152C)();
        if (D_00161898 != 0) {
            status = D_00161898->funcs->getStatus(D_00161898);
            if ((u32)(status - 3) < 2) {
                D_00161898->funcs->stop(D_00161898);
                D_00161898->funcs->destroy(D_00161898);
                func_0010F570(D_0016CB9C);
                D_00161898 = 0;
            }
        }
    }
}
