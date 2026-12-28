#include "common.h"

typedef struct {
    u16 id;
    u16 index;
} S216C98Entry;

typedef struct {
    u8 pad0[0x2C];
    u8 *records;
    u8 pad30[0x38];
    S216C98Entry *table;
} S216C98;

u8 *func_00216C98(S216C98 *arg0, s32 arg1) {
    S216C98Entry *t = arg0->table;
    s32 i;

    if (t != 0) {
        i = 0;
//{
        do {
            if (t[i].id == arg1) {
                return arg0->records + t[i].index * 0x44;
            }
        } while (t[i++].id != 0);
//|
        {
            u16 id;
            do {
                id = t[i].id;
                if (id == arg1) {
                    return arg0->records + t[i].index * 0x44;
                }
                i++;
            } while (id != 0);
        }
//}
    }
    return 0;
}
