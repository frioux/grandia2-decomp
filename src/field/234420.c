#include "common.h"

typedef struct  {
    s32 unk0;
    s16 *code;
} S234420Script;
typedef struct S234420Node {
    u8 pad0[4];
    S234420Script *script;
    u8 pad8[0x24];
    struct S234420Node *child;
    struct S234420Node *next;
} S234420Node;
typedef struct  {
    u32 count;
    u16 ids[1];
} S234420Map;
typedef struct  {
    u32 count;
    struct  {
        u16 id;
        u16 pad;
    } entries[1];
} S234420Table;

void ChrModelRemapTextureIds(S234420Node *node, S234420Table *table) {
    u16 entryId;
    s16 *p;
    s32 op;
    u16 value;
    s32 code;
    u32 index;
    do {
        while (node != 0) {
            if (node->script != 0 && (p = node->script->code) != 0) {
                for (code = *p++; code != 0xFF; code = *p++) {
                    op = code & 0xFF;
                    if (op >= 8) {
                        if (op < 0x10) {
                            if (op == 8) {
                                value = *(u16 *)p;
                                if ((value & 0x1FFF) < table->count) {
                                    index = value & 0x1FFF;
                                    value &= 0xE000;
                                    *(u16 *)p = value;
                                    entryId = table->entries[index].id;
                                    value |= entryId;
                                    *(u16 *)p = value;
                                }
                            }
                            p++;
                        } else {
                            if (op >= 0x40) {
                                *(u16 *)(p - 1) |= 0x8000;
                            }
                            p += *p + 1;
                        }
                    }
                }
            }
            if (node->child != 0) {
                ChrModelRemapTextureIds(node->child, table);
            }
            node = node->next;
        }
    } while (0);
}
