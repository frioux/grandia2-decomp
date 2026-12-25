#include "common.h"

typedef struct {
    u8 pad[4];
    u16 buttons;
    u8 pad2[0x1A];
} S;
extern void func_00252888(void);
extern s32 func_00252EE0(s32, s32, S *);

u16 func_00253088(s32 a, s32 b) {
    S s;

    func_00252888();
    if (!func_00252EE0(a, b, &s)) {
        return s.buttons;
    }
    /* no value on failure */
}
