/* Parked: score 2725. Loads a battle's stage; D_001655C8 is kept in another register and the stack differs. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 set;
    s32 view;
} Setup0012AFA0;
typedef struct  {
    s32 words[0x16];
} Camera0012AFA0;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Item0012AFA0;
typedef struct  {
    Item0012AFA0 *items;
    u32 count;
} List0012AFA0;
typedef struct  {
    s32 ready;
    void *textures[2];
    List0012AFA0 lists[2];
    u8 pad1C[0x18];
    u8 *models;
    u32 modelCount;
} Stage0012AFA0;
typedef struct  {
    s32 words[11];
} Object0012AFA0;
extern Setup0012AFA0 D_001655C8;
extern s32 btlStartMode;
extern s32 *D_00161878;
extern Camera0012AFA0 D_001655E8;
extern Stage0012AFA0 D_0016D8E8;
extern s32 gSpecialBattle;
extern s32 D_00161884;
extern s32 D_00165D48;
extern s32 D_00161AA0;
extern s32 D_00161AA4;
extern s32 D_00161AA8;
extern s32 ArchiveRead();
extern u8 *PackEntry();
extern void *func_0010F410();
extern void *func_0010F748(s32 **stream);
extern s32 EffectTableFind();
extern void func_0012ABE0(void);
extern void func_00128FB0(void);
extern void func_0012BB50(void);
extern void func_0012BC50(void);

void func_0012AFA0(void) {
    struct  {
        s32 first[4];
        s32 *cursor;
        s32 second[3];
    } work;
    u8 *entry;
    Object0012AFA0 *objects;
    Object0012AFA0 *object;
    u32 *found;
    u32 i;
    u32 j;
    s32 n;
    s32 n_b;
    if (D_001655C8.set <= 0) {
        D_001655C8.set = 1;
    }
    if (btlStartMode == 0) {
        if (!ArchiveRead(7, D_001655C8.set, D_00161878)) {
            return;
        }
    }
    entry = PackEntry(D_00161878, 0);
    D_001655E8 = *((Camera0012AFA0 *) (entry + (D_001655C8.view * 0x58)));
    for (n_b = 0; n_b < 2; n_b++) {
        work.cursor = (s32 *) (PackEntry(D_00161878, n_b + 1, j) + 8);
        D_0016D8E8.lists[n_b].count = *work.cursor;
        D_0016D8E8.lists[n_b].items = func_0010F410((*work.cursor) * (sizeof(Item0012AFA0)), 0);
        work.cursor++;
        for (j = 0; j < D_0016D8E8.lists[n_b].count; j++) {
            D_0016D8E8.lists[n_b].items[j].unk8 = *(work.cursor++);
        }
        D_0016D8E8.textures[n_b] = func_0010F748(&work.cursor);
    }
    if ((btlStartMode == 0) || (gSpecialBattle < 0x65)) {
        if (!ArchiveRead(8, D_001655C8.set, D_00161878)) {
            return;
        }
        D_0016D8E8.modelCount = *D_00161878;
        D_0016D8E8.models = func_0010F410((*D_00161878) * 0xC);
        objects = (*((Object0012AFA0 *(**)(s32)) memAllocSlot))((*D_00161878) * (sizeof(Object0012AFA0)));
        object = objects;
        {
            u8 *model = D_0016D8E8.models;
            for (i = 0; i < D_0016D8E8.modelCount; i++) {
                (*((s32 (**)(Object0012AFA0 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(object, PackEntry(D_00161878, i), 0, 0, 0);
                found = (*((u32 *(**)(s32 *, s32 *, s32)) njLoadPvrHeaderSlot))(work.first, work.second, object->words[0]);
                if (found != 0) {
                    found[-2] |= 0x8000;
                }
                (*((s32 (**)(u8 *, Object0012AFA0 *, s32, s32)) njSetTextureNameSlot))(model, object, 0, 0x40000000);
                model += 0xC;
                object++;
            }
        }
        (*((s32 (**)(void *)) memFreeSlot))(objects);
        (*((s32 (**)(void *)) njLoadTextureSlot))(&D_0016D8E8.models);
    }
    func_0012BB50();
    if (D_00161884 >= 0) {
        D_00165D48 = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < D_0016D8E8.lists[n].count; j++) {
                do {
                }
                while (0);
                D_0016D8E8.lists[n].items[j].unk8 = EffectTableFind(D_0016D8E8.lists[n].items[j].unk8, n);
            }
        }
        func_0012ABE0();
        func_00128FB0();
        func_0012BC50();
        D_0016D8E8.ready = 1;
        D_00161AA0 = D_001655E8.words[8];
        D_00161AA4 = D_001655E8.words[9];
        D_00161AA8 = D_001655E8.words[10];
    }
}
