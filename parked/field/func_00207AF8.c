#include "common.h"

extern s32 D_0023A3DC;
extern s32 D_002480D8;
extern s32 D_002480DC;
extern void func_001F8288(void);
extern void func_001F8490(void);
extern s32 func_001FA328(void);

/* the state of a disc read, restarting it on an error */
s32 func_00207AF8(s32 file) {
    s32 state;

    if (D_0023A3DC >= 0x15) {
        (*(void (**)(s32, s32)) 0x103E34)(1, file);
    }
    state = (*(s32 (**)(s32)) 0x100028)(file);
    if (func_001FA328() == 1) {
        func_001F8288();
    }
    if (state == 1 || state == 4) {
        func_001F8490();
//{
        D_0023A3DC++;
//|
        D_0023A3DC += 1;
//|
        D_0023A3DC = D_0023A3DC + 1;
//|
        {
            s32 tries = D_0023A3DC + 1;

            D_0023A3DC = tries;
        }
//}
        (*(void (**)(s32, s32, s32)) 0x10003C)(file, D_002480DC, D_002480D8);
        return 2;
    }
    D_0023A3DC = 0;
    return state;
}
