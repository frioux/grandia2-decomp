/* score 1381 - the disc keeps separate addresses for the two halves of the part list's entries */
#include "common.h"

typedef struct {
    u16 flags;
    u16 value;
} S209950Key;

typedef struct {
    u16 count;
    S209950Key keys[1];
} S209950Keys;

typedef struct {
    u16 id;
    u16 frame;
} S209950Entry;

typedef struct {
    u8 pad0[2];
    u16 unk2;
    u32 flags;
    u8 pad8[0x30];
    u16 unk38;
    u8 pad3A[0xA];
} S209950Node;

typedef struct {
    u8 pad0[4];
    void *source;
    s32 unk8;
    u8 padC[8];
    S209950Keys *keys;
} S209950Src;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 kind;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 x;
    f32 y;
    f32 z;
    S209950Node *root;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u8 unk36;
    u8 unk37;
    s32 unk38;
    S209950Src *src;
    s32 unk40;
    f32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    S209950Entry *list;
    s32 unk6C;
} S209950;

extern S209950 *MdlPoolAllocModel(void);
extern S209950Node *func_00209740(void *);
extern s32 ChrModelCountParts(S209950Node *);
extern S209950Entry *MdlPoolAllocWords(s32);
extern S209950Node *ModelNodeByIndex(S209950 *, s32);

S209950 *ChrModelCreate(S209950Src *src) {
    S209950 *obj;
    S209950Node *root;
    S209950Node *node;
    S209950Keys *keys;
    S209950Entry *list;
    s32 used;
    s32 count;
    s32 n;
    s32 i;
    u32 offset;
    u16 flags;
    s32 value;
    s32 unk8;
    s32 unused[4];

    obj = MdlPoolAllocModel();
    unk8 = src->unk8;
    root = func_00209740(src->source);
    obj->unk0 = 0;
    obj->unk2 = 0;
    obj->kind = 7;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk18 = 0;
    obj->unk1C = 0;
    obj->x = 1.0f;
    obj->y = 1.0f;
    obj->z = 1.0f;
    obj->root = root;
    obj->unk30 = ChrModelCountParts(root);
    obj->unk37 = 0;
    obj->unk36 = 0xFF;
    obj->unk64 = unk8;
    obj->unk32 = 0x1400;
    obj->unk34 = 0;
    obj->unk44 = 1.0f;
    obj->unk40 = 0;
    obj->src = src;
    obj->unk48 = 0;
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->unk54 = 0;
    obj->unk58 = 0;
    obj->unk5C = 0;
    obj->unk60 = 0;
    obj->list = NULL;
    keys = src->keys;
    if (keys == NULL) {
        return obj;
    }
    {
        count = keys->count;
        n = 0;
        for (i = 0; i < count; i++) {
            if (keys->keys[i].flags != 0) {
                n++;
            }
        }
        list = NULL;
        if (n > 0) {
            list = MdlPoolAllocWords(n + 1);
            obj->list = list;
        }
        root = obj->root;
        used = 0;
        for (i = 0; i < count; i++) {
            node = ModelNodeByIndex(obj, i);
            if (node != NULL) {
                offset = (u32) ((u8 *) node - (u8 *) root) / sizeof(S209950Node);
                flags = keys->keys[i].flags;
                value = keys->keys[i].value;
                if (value & 1) {
                    node->flags |= 8;
                }
                if (value & ~1) {
                    value &= ~1;
                    node->unk38 |= (value & ~0xFF) | ((value << 1) & 0xFE) | 2;
                }
                node->unk2 = keys->keys[i].flags;
                if (flags != 0 && list != NULL) {
                    list[used].id = flags;
                    list[used].frame = offset;
                    used++;
                }
            }
        }
        if (list == NULL)
            return obj;
        list[used].id = 0;
        list[used].frame = 0;
    }
    return obj;
}
