#include "common.h"

extern s32 D_00249508;
extern u32 D_0024950C;

//{
u32 func_0021F500(s32 *table) {
    u32 end;
    u32 aligned;
    D_0024950C = end = (u32) table;
    *table = 0;
    end += 0x25C;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//|
u32 func_0021F500(s32 *table) {
    u32 end;
    u32 aligned;
    D_0024950C = (u32) table;
    end = D_0024950C;
    *table = 0;
    end += 0x25C;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//|
u32 func_0021F500(s32 *table) {
    u32 end;
    u32 aligned;
    D_0024950C = (u32) table;
    *table = 0;
    end = D_0024950C + 0x25C;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//|
u32 func_0021F500(s32 *table) {
    u32 end = (u32) table;
    u32 aligned;
    *(s32 **) &D_0024950C = table;
    *table = 0;
    end += 0x25C;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//|
u32 func_0021F500(u32 end) {
    u32 aligned;
    D_0024950C = end;
    *(s32 *) D_0024950C = 0;
    end += 0x25C;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//|
u32 func_0021F500(u32 table) {
    u32 end = table;
    u32 aligned;
    D_0024950C = end;
    end += 0x25C;
    *(s32 *) table = 0;
    if (end & 0x1F) {
        aligned = (end & ~0x1F) + 0x20;
    } else {
        aligned = end;
    }
    D_00249508 = 0;
    return aligned;
}
//}
