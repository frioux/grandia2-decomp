#include "common.h"
#include "slots.h"

extern u8 D_0023A3F8;

void func_00207E68(s32 arg0) {
    *(s32 *)((u8 *)((&D_0023A3F8 + (D_0023A3F8 * 4))) + 4) = arg0;
    D_0023A3F8 += 1;
}

typedef struct {
    u8 pad0[3];
    u8 state;
    s32 handle;
    u8 group;
    u8 id;
    u8 padA[2];
    s32 buffer;
    s32 unk10;
    s32 sectors;
    s32 (*alloc)(s32);
} S207E90;

extern s32 D_0023A3E0;
extern s32 D_0023A3E4;
extern s32 D_0023A3E8;
extern s32 D_0023A3EC;
extern S207E90 *D_002480CC;
extern S207E90 **func_00207E00(void);
extern void func_001F8380(s32);

void func_00207E90(void) {
    S207E90 **next;
    s32 group;
    s32 id;
    s32 file;
    s32 size;
    s32 data;
    s32 state;

    switch (D_0023A3E0) {
    case 0:
        next = func_00207E00();
        if (next == 0) {
            break;
        }
        D_002480CC = *next;
        D_0023A3E0++;
    case 1:
        group = D_002480CC->group;
        id = D_002480CC->id;
        file = func_00252480(group, id);
        if (file == 0) {
            break;
        }
        D_002480CC->handle = file;
        size = (*(s32 (**)(s32))func_00251FD8Slot)(file);
        D_002480CC->sectors = size;
        if (size == 0) {
            (*(void (**)(s32))func_00251F70Slot)(file);
            D_0023A3E0 = 0;
            D_002480CC->state = 2;
            break;
        }
        data = D_002480CC->alloc(size << 11);
        if (data == 0) {
            (*(void (**)(s32))func_00251F70Slot)(file);
            D_002480CC->state = 2;
            D_0023A3E0 = 0;
            func_001F8380(0x15);
            break;
        }
        D_002480CC->buffer = data;
        (*(s32 (**)(s32, s32))func_00252610Slot)(file, size);
        D_002480CC->state = 1;
        D_0023A3E0++;
        break;
    case 2:
        file = D_002480CC->handle;
        state = (*(s32 (**)(s32))func_00252010Slot)(file);
        if (state == 4) {
            if (D_0023A3E4 == 0) {
                D_0023A3EC = 30;
                D_0023A3E4 = 1;
                D_0023A3E8++;
            }
            if (D_0023A3EC != 0) {
                D_0023A3EC--;
                break;
            }
            (*(s32 (**)(s32, s32, s32))func_00252610Slot)(file, D_002480CC->sectors, D_002480CC->buffer);
            D_0023A3E4 = 0;
        } else if (state == 3) {
            D_0023A3E8 = 0;
            (*(void (**)(s32))func_00251F70Slot)(file);
            D_002480CC->state = 2;
            D_0023A3E0 = 0;
        }
        break;
    }
    if (D_0023A3E8 > 20u) {
        func_00250730(1, (group << 16) + id);
    }
}
