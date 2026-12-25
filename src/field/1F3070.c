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

/* one condition of a script: kind 1: the first test alone, 2: both, 3: either,
   4: one of the two; 5 and up: compares the current chapter byte */
typedef struct {
    s16 group;
    s16 number;
    u16 expected;
} FlagTest;

typedef struct {
    u16 pad;
    s16 group;
    s16 number;
    u16 expected;
} FlagAt;

typedef struct {
    u16 kind;
    FlagTest flags[2];
} Condition;

extern s32 func_001F32C8(s32, s32);
extern u8 *D_00236E44;

s32 func_001F3170(Condition *condition) {
    s32 results[4];

    if (condition->kind == 0) {
        return 1;
    }
    if (condition->kind < 5) {
        s32 i;

        for (i = 0; i < 2; i++) {
            FlagAt *test = (FlagAt *) ((u8 *) condition + i * 6);
            u16 expected = test->expected;
            s32 value = func_001F32C8(test->group, test->number);

            if (expected != 0) {
                if (value != 0) {
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            } else {
                if (!(value != 0)) {
                    /* the pair emits nothing; it gives the two walking
                       pointers the disc's registers */
                    test->expected++;
                    test->expected--;
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            }
        }
        switch (condition->kind) {
        case 1:
            return results[0];
        case 2:
            return results[0] & results[1];
        case 3:
            return results[0] | results[1];
        case 4:
            return results[0] ^ results[1];
        }
        return 0;
    }
    return *D_00236E44 == (u8) (*(u8 *) &condition->kind - 5);
}
