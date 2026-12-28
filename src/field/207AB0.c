#include "common.h"
#include "slots.h"

extern s32 D_002480D4;
extern s32 D_002480D8;
extern s32 D_002480DC;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void func_00207AB0(s32 a, s32 b, s32 c) {
    D_002480D4 = a;
    D_002480DC = b;
    D_002480D8 = c;
    (*(s32 (**)(s32, s32, s32))func_00252610Slot)(D_002480D4, D_002480DC, D_002480D8);
}

extern s32 D_0023A3DC;
extern void func_001F8288(void);
extern s32 func_001F8490(void);
extern s32 func_001FA328(void);

/* the state of a disc read, restarting it on an error */
s32 func_00207AF8(s32 file) {
    s32 state;

    if (D_0023A3DC >= 0x15) {
        func_00250730(1, file);
    }
    state = (*(s32 (**)(s32)) func_00252010Slot)(file);
    if (func_001FA328() == 1) {
        func_001F8288();
    }
    if (state == 1 || state == 4) {
        func_001F8490();
        D_0023A3DC++;
        (*(void (**)(s32, s32, s32)) func_00252610Slot)(file, D_002480DC, D_002480D8);
        return 2;
    }
    D_0023A3DC = 0;
    return state;
}
