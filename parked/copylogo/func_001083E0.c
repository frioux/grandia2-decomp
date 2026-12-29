// Parked: score 0 alone. Its jump table pads .rodata past the end of the file.
/* Parked: matches in isolation; its jump table would pad .rodata 4 bytes past
 * the end of COPYLOGO.BIN. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x10];
    s32 pressed;
} Pad;

extern Pad *D_0010AE00;
extern s16 D_0010AE04;
extern s32 D_00108928;
extern s8 D_00108938;
extern s8 D_00108939;
extern u32 D_0010AC98;
extern u16 D_0010AC90;
extern s32 func_00108670(void);
extern void func_001085E8(s8 state, f32 step);
extern void func_00108568(s8 arg0);

s32 func_001083E0(void) {
    s32 fade;
    s32 result;

    D_0010AE00 = padGetPeripheral(0);
    D_00108939 = fade = func_00108670();
    if ((D_0010AE00->pressed & 8) && D_0010AC98 >= 0xF0) {
        D_0010AE04 = 0;
        if ((s8)fade == 1) {
            D_00108939 = 0;
        }
    }
    switch (D_00108928) {
    case 0:
        D_00108938 = 0;
        func_001085E8(1, 0.02f);
        D_00108928++;
        break;
    case 1:
        if (D_00108939 == 0) {
            D_0010AE04 = D_0010AC90;
            D_00108928++;
        }
        break;
    case 2:
        if (--D_0010AE04 <= 0) {
            func_001085E8(2, 0.02f);
            D_00108928++;
        }
        break;
    case 3:
        if (D_00108939 == 0) {
            D_00108928++;
        }
        break;
    case 4:
        D_00108928 = -1;
        break;
    }
    func_00108568(D_00108938);
    result = 0;
    if (D_00108928 <= -1) {
        result = D_00108928;
    }
    return result;
}
