#include "common.h"

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} S233CB0_temp_v1;

void func_00233CB0(void *arg0) {
    S233CB0_temp_v1 *temp_v1;
    temp_v1 = arg0 + 0x18;
    *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
    *((u32 *) (((u8 *) arg0) + 0)) = 0xFFFFFFFF;
    *((u32 *) (((u8 *) arg0) + 4)) = 0xFFFFFFFF;
    *((s32 *) (((u8 *) arg0) + 8)) = 0;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0;
    temp_v1->unk24 = 0;
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
    temp_v1->unk8 = 0;
    temp_v1->unkC = 0;
    temp_v1->unk10 = 0;
    temp_v1->unk14 = 0;
    temp_v1->unk18 = 0;
    temp_v1->unk1C = 0;
    temp_v1->unk20 = 0;
    temp_v1->unk4 = 0;
}

typedef struct  {
    u32 id;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 state;
    u8 pad14[0x18];
    s32 size;
    u8 pad30[0x10];
    u16 unk40;
    u16 unk42;
} S233D00;
extern void NoteLogAdd(s32, s32);
extern void func_00233A88(u32);
extern void func_00233CB0(void *);

s32 func_00233D00(void *data) {
    s32 info[4];
    s32 head[4];
    S233D00 *slot;
    S233D00 *slots;
    s32 *header;
    s32 *tag;
    s32 free;
    s32 i;
    s32 count;
    header = (*((s32 *(**)(s32 *, s32 *, void *)) 0x100778))(info, head, data);
    if (header == 0) {
        return 0;
    }
    if (head[0] > 0xFFFFFFEF) {
        return 0;
    }
    slot = *(*((S233D00 ***) 0x1020BC));
    slots = slot;
    count = *(*((s32 **) 0x1020C0));
    for (i = 0; i < count; i++) {
        if (slot->id == head[0]) {
            return 0;
        }
        slot++;
    }
    slot = slots;
    free = 1;
    for (i = 0; i < count; i++) {
        if (slot->id == 0xFFFFFFFF) {
            free = 0;
            break;
        }
        slot++;
    }
    if (free) {
        return 0;
    }
    slot->id = head[0];
    tag = header - 2;
    if (((((((((((((((((((((((((((((((((((((head[0] == 0x0284FFDB) || (head[0] == 0x02C4FFFF)) || (head[0] == 0x0384FFFF)) || (head[0] == 0x0384FFFB)) || (head[0] == 0x0404FFFB)) || (head[0] == 0x0404FFB6)) || (head[0] == 0x0404FFB7)) || (head[0] == 0x0404FFBC)) || (head[0] == 0x0504FFB3)) || (head[0] == 0x0504FFFE)) || (head[0] == 0x0504FFDC)) || (head[0] == 0x0544FFEB)) || (head[0] == 0x0544FFFC)) || (head[0] == 0x0584FFE2)) || (head[0] == 0x0604FFFF)) || (head[0] == 0x06C4FFB0)) || (head[0] == 0x06C4FFFE)) || (head[0] == 0x06C4FFE1)) || (head[0] == 0x0704FFDD)) || (head[0] == 0x0784FFFD)) || (head[0] == 0x0804FFF3)) || (head[0] == 0x0804FFFF)) || (head[0] == 0x0884FFFF)) || (head[0] == 0x0904FFF6)) || (head[0] == 0x0904FFEB)) || (head[0] == 0x0904FFDC)) || (head[0] == 0x0984FFE1)) || (head[0] == 0x0984FFED)) || (head[0] == 0x09C4FFC6)) || (head[0] == 0x09C4FFDB)) || (head[0] == 0x09C4FFEC)) || (head[0] == 0x09C4FFEF)) || (head[0] == 0x0A04FFD5)) || (head[0] == 0x0A04FFE7)) || (head[0] == 0x0A44FFF1)) || (head[0] == 0x0A44FFCC)) || (head[0] == 0x0D04FFF6)) {
        *tag |= 0x8000;
        info[0] |= 0x8000;
    }
    if ((*((s32 (**)(S233D00 *, s32 *)) 0x1006EC))(slot, info) == (-1)) {
        NoteLogAdd(0xA0000, 0);
        func_00233CB0(slot);
        return 0;
    }
    if ((*((s32 (**)(S233D00 *, void *, s32, s32)) 0x100788))(slot, header, 0, slot->size) == (-1)) {
        NoteLogAdd(0xA0001, 0);
        func_00233CB0(slot);
        return 0;
    }
    while ((*((s32 (**)(void)) 0x100780))() != 1) {
    }
    (*((void (**)(S233D00 *)) 0x100A2C))(slot);
    {
        u32 key = head[0];
        slot->state = 2;
        slot->id = key;
        slot->unk42 = 0;
        slot->unk40 = 0;
    }
    return 1;
}

typedef struct  {
    u32 tag;
    u32 size;
    u32 data;
} S234188;

s32 func_00234088(u8 *p, s32 size) {
    u8 *end = p + size;
    void *buf;
    void (**new_var2)(void *, u8 *); /* matching quirk */
    void **new_var; /* matching quirk */
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        new_var2 = (void (**)(void *, u8 *)) 0x103E30;
        buf = p;
        if (((S234188 *) buf)->tag == 0x58494247) {
            func_00233D00(p);
            func_00233A88(((S234188 *) p)->data);
        }
        new_var = &buf;
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) (*((s32 (**)(s32)) 0x1017A8))(((S234188 *) p)->data);
            (*new_var2)(*new_var, p + 0xC);
            func_00233A88(((S234188 *) (*new_var))->data);
            func_00233D00(*new_var);
            (*((void (**)(void *)) 0x101798))(*new_var);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}

s32 func_00234188(u8 *p, s32 size) {
    S234188 *new_var; /* matching quirk */
    u8 *end = p + size;
    void *buf;
    int new_var2; /* matching quirk */
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        if (p) {
            new_var = (S234188 *) p;
        } else {
            new_var = (S234188 *) p;
        }
        if (new_var->tag == 0x58494247) {
            func_00233D00(p);
        }
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) (*((s32 (**)(s32)) 0x1017A8))(((S234188 *) p)->data);
            new_var2 = 0x101798;
            (*((void (**)(void *, u8 *)) 0x103E30))(buf, p + 0xC);
            func_00233D00(buf);
            (*((void (**)(void *)) new_var2))(buf);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}
