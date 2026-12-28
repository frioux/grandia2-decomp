#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[0x44];
    u32 pressed;
} Pad00161808;
extern volatile u32 D_00108040;
extern Pad00161808 D_00161808;
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern char D_00167218[];
extern char D_00167228[];
extern char D_00167238[];
extern void func_00113F48(void);
extern void func_00113F50(void);
extern void func_0010E350(s32, s32);

void func_00113DB8(void) {
    switch (D_00108040 & 0xFFF0) {
        case 0x1310:
            func_00113F48();
            break;
        case 0x1320:
            func_00113F50();
            break;
        default:
            if (D_00161808.pressed & 0x10) {
            if ((--D_00164B2C) < 0) {
                D_00164B2C = 1;
            }
        } else
            if (D_00161808.pressed & 0x20) {
            if ((++D_00164B2C) >= 2) {
                D_00164B2C = 0;
            }
        }
            if (D_00161808.pressed & 4) {
            switch (D_00164B2C) {
                case 0:
                    D_00164B28 = 0;
                    D_00164B30 = 0;
                    D_00108040 |= 0x1310;
                    D_00164B2C = 0;
                    break;
                case 1:
                    D_00164B28 = 0;
                    D_00164B30 = 0;
                    D_00108040 |= 0x1320;
                    D_00164B2C = 0;
                    break;
            }
        }
            (*((void (**)(s32, const char *)) njPrintSlot))(0x10007, D_00167218);
            func_0010E350(1, D_00164B2C + 9);
            (*((void (**)(s32, const char *)) njPrintSlot))(0x30009, D_00167228);
            (*((void (**)(s32, const char *)) njPrintSlot))(0x3000A, D_00167238);
            break;
    }
}
