#include "common.h"

extern void ChrMotUpdate(s32);
extern s32 *fldModelTable;

void FldObjUpdateMotions(void) {
    s32 temp_v1;
    s32 var_s0;
    var_s0 = 0;
    if ((*fldModelTable) > 0) {
        do {
            temp_v1 = var_s0 * 4;
            var_s0 += 1;
            ChrMotUpdate(*((s32 *) (((u8 *) ((s32 *) (((u8 *) fldModelTable) + temp_v1))) + 4)));
        }
        while (var_s0 < (*fldModelTable));
    }
}

typedef struct S20DF80Node {
    u8 pad0[8];
    s32 unk8;
    u8 pad[0x24];
    struct S20DF80Extra *unk30;
    struct S20DF80Node *next;
} S20DF80Node;

typedef struct S20DF80Extra {
    s16 type;
    s16 unk2;
    u8 pad4[4];
    struct S20DF80Extra *unk8;
    u8 unkC[0xC];
    u8 unk18[1];
} S20DF80Extra;

typedef struct {
    u8 pad0[0x30];
    S20DF80Node *head;
} S20DF80List;

typedef struct {
    u8 pad0[0x2C];
    S20DF80List *list;
} S20DF80;

extern S20DF80Extra *MdlPoolAllocPart(void);
extern void ModelCalcBounds(S20DF80Extra *, u8 *, u8 *);

void FldObjSetupNodes(S20DF80 *arg0) {
    S20DF80List *list;
    S20DF80Node *node;
    S20DF80Extra *extra;
    S20DF80Extra *old;

    if (arg0 != 0 && (list = arg0->list) != 0 && (node = list->head) != 0) {
        do {
            if (node->unk8 == 0 && node->unk30 != 0) {
                extra = MdlPoolAllocPart();
                ModelCalcBounds(node->unk30, extra->unkC, extra->unk18);
                old = node->unk30;
                node->unk30 = extra;
                extra->unk8 = old;
                extra->unk2 = 0;
                extra->type = 0x1001;
            }
            node = node->next;
        } while (node != 0);
    }
}
