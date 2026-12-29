/* score 60; only the order of the last two stores (slot kind and state reset) differs */
#include "common.h"
#include "slots.h"

extern s32 gFieldWorkBuffer;
extern s32 D_0023A8E8;
extern s32 D_0023A34C;
extern s32 D_00248130;
extern s32 D_00239E58;
extern s32 D_00239E5C;
extern char D_00244E90[];
extern u8 D_248700[];
extern s32 func_0020C518(void);
extern void func_0020C108(void);
extern void func_00207950(s32, char *, u8 *, s32);
extern s32 func_00207A38(s32, s32);
extern void func_00207AB0(s32, s32, s32);
extern s32 func_00207AF8(s32);
extern void func_00234188(s32, s32);
extern void FileChunkParse(s32, s32, s32);
extern s32 FieldHeapAlloc(s32);

s32 func_0020C5F0(void) {
    s32 file;
    s32 size;
    s32 data;

    D_00248130 = gFieldWorkBuffer;
    switch (D_0023A8E8) {
    case 0:
        if (func_0020C518() == 0) {
            break;
        }
        D_0023A8E8++;
    case 1:
        func_0020C108();
        D_0023A8E8++;
        break;
    case 2:
        func_00255838(D_0023A34C);
        func_00207950(0x82, D_00244E90, D_248700, 4);
        file = func_00207A38(0x82, 0);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = memAlloc(size << 11);
        func_00207AB0(file, size, data);
        while (func_00207AF8(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        func_00234188(data, size << 11);
        (*(void (**)(s32))memFreeSlot)(data);
        D_0023A8E8++;
        break;
    case 3:
        file = func_00207A38(0x82, 1);
        size = (*(s32 (**)(s32))afsGetSectorsSlot)(file);
        data = FieldHeapAlloc(size << 11);
        func_00207AB0(file, size, data);
        while (func_00207AF8(file) != 3) {
        }
        (*(void (**)(s32))afsCloseSlot)(file);
        FileChunkParse(data, size << 11, D_00248130);
        D_0023A8E8 = 0;
        D_00239E5C = 2;
        D_00239E58 = ((s32 *)D_00248130)[2];
        return 1;
    }
    return 0;
}
