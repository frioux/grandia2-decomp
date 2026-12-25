#include "common.h"

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x94];
} Object;
typedef struct {
    s32 count;
    Object *objects;
} ObjectList;
extern ObjectList *D_0023934C;

void func_001F3070(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < D_0023934C->count)) {
        temp_a0 = (arg0 * 0x98) + (s32)D_0023934C->objects;
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 6);
        if (temp_v1 & 0x10) {
            *(u16 *)((u8 *)(temp_a0) + 6) = (u16) (temp_v1 | 0x20);
        }
    }
}

void func_001F30C0(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < D_0023934C->count)) {
        temp_a0 = (arg0 * 0x98) + (s32)D_0023934C->objects;
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 6);
        if (temp_v1 & 0x10) {
            *(s8 *)((u8 *)(temp_a0) + 0) = 0;
            *(u16 *)((u8 *)(temp_a0) + 6) = (u16) (temp_v1 & 0xFFEF);
        }
    }
}

extern void func_001F3008(s16);

void func_001F3110(s16 id) {
    s32 i;

    for (i = 0; i < D_0023934C->count; i++) {
        if (D_0023934C->objects[i].id == id) {
            func_001F3008(i);
            break;
        }
    }
}
