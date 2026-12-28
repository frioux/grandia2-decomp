#include "common.h"

typedef struct  {
    s32 x;
    s32 y;
    s32 z;
} Node;
typedef struct  {
    Node *nodes;
    u32 count;
} Pack;
typedef struct  {
    s32 id;
    void *pose;
    Pack *main;
} PoseEntry;
typedef struct  {
    s32 count;
    PoseEntry entry[1];
} PoseTable;
typedef struct  {
    u8 unk0[0x40];
    s16 weapon;
    u8 unk42[0x286];
    s16 secondWeapon;
} Party;
typedef struct  {
    u8 unk0[0x3E];
    s8 kind;
    u8 unk3F[0x11];
} Item;
typedef struct  {
    s32 id;
    u8 unk4[4];
    void *pose;
    u8 unkC[0x14];
    Node *nodePointer;
    u32 nodeCount;
    void *matrices;
    void *extraMatrices;
    void *buffer;
    void *secondBuffer;
    void *motion;
    u8 unk3C[0x20];
    void *secondMotion;
    u8 unk60[0x10];
    void *texture;
    u8 unk74[0x20];
    void *secondTexture;
    u8 unk98[0x10];
    Node nodes[4];
    Pack *main;
    Pack *extra;
} Model;
extern s32 btlStartMode;
extern s32 *D_00161878[];
extern PoseTable *D_00161804;
extern Party *D_00161B04;
extern Item *gItems;
extern s32 ArchiveRead(s32, s32, void *);
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *func_0010F748();
extern void func_0010F878(void *, void *);
extern void *func_0010F410(s32);
extern void func_0010F7F0(u8 **, void *);
extern void func_0010DB98(void *, u32);
extern void func_0010D5D8(void **, void **, void *);

void func_00145D78(Model *model) {
    u8 *stream;
    u8 *second;
    u8 *third;
    Node *node;
    u32 i;
    if (btlStartMode == 0) {
        if (ArchiveRead(9, model->id - 1, D_00161878[0]) == 0) {
            return;
        }
        stream = PackEntry(D_00161878[0], 0);
        model->main = func_0010F748(&stream);
        model->pose = func_0010F748(&stream);
        func_0010F878(D_00161878[0], model->main);
    } else {
        PoseEntry *entry = D_00161804->entry;
        s32 j;
        for (j = 0; j < D_00161804->count; j++, entry++) {
            if (entry->id == model->id) {
                break;
            }
        }
        model->main = entry->main;
        model->pose = entry->pose;
    }
    if (ArchiveRead(4, (model->id - 1) * 16, D_00161878[0]) == 0) {
        return;
    }
    second = PackEntry(D_00161878[0], 0);
    model->motion = func_0010F748(&second);
    model->texture = PackEntryCopy(D_00161878[0], 1);
    second = PackEntry(D_00161878[0], 2);
    model->secondMotion = func_0010F748(&second);
    model->secondTexture = PackEntryCopy(D_00161878[0], 3);
    if (model->id == 1) {
        if (btlStartMode == 0) {
            if (ArchiveRead(4, 5, D_00161878[0]) == 0) {
                return;
            }
        } else {
            switch (gItems[D_00161B04->weapon].kind) {
                case 1:
                    if (ArchiveRead(4, 7, D_00161878[0]) == 0) {
                    return;
                }
                    break;
                case 0xE:
                    if (ArchiveRead(4, 6, D_00161878[0]) == 0) {
                    return;
                }
                    break;
                default:
                    if (ArchiveRead(4, 5, D_00161878[0]) == 0) {
                    return;
                }
                    break;
            }
        }
        third = PackEntry(D_00161878[0], 0);
        model->extra = func_0010F748(&third);
        model->buffer = func_0010F410(0x2800);
        func_0010F7F0(&third, model->buffer);
    } else
        if (model->id == 7) {
        if ((btlStartMode != 0) && (gItems[D_00161B04->secondWeapon].kind == 0x12)) {
            if (ArchiveRead(4, 0x65, D_00161878[0]) == 0) {
                return;
            }
        } else {
            if (ArchiveRead(4, 0x66, D_00161878[0]) == 0) {
                return;
            }
        }
        third = PackEntry(D_00161878[0], 0);
        model->extra = func_0010F748(&third);
        model->buffer = func_0010F410(0xC00);
        func_0010F7F0(&third, model->buffer);
    } else {
        third = PackEntry(D_00161878[0], 4);
        model->extra = func_0010F748(&third);
        {
            u8 *saved = third;

            model->buffer = func_0010F748(&third);
            if (model->extraMatrices != 0) {
                if (model->id == 3) {
                    u32 *part;

                    third = PackEntry(D_00161878[0], 5);
                    part = func_0010F748(&third);
                    model->secondBuffer = part;
                    *part &= 0xFFFFFFF8;
                } else {
                    third = saved;
                    model->secondBuffer = func_0010F748(&third);
                }
            }
        }
    }
    func_0010F878(D_00161878[0], model->extra);
    node = model->nodePointer = model->nodes;
    for (i = 0; i < model->main->count; i++) {
        *(node++) = model->main->nodes[i];
    }
    for (i = 0; i < model->extra->count; i++) {
        *(node++) = model->extra->nodes[i];
    }
    model->nodeCount = model->main->count + model->extra->count;
    func_0010DB98(model->buffer, model->main->count);
    func_0010D5D8(&model->pose, &model->buffer, model->matrices);
    if (model->extraMatrices != 0) {
        func_0010DB98(model->secondBuffer, model->main->count);
        if (model->id != 3) {
            func_0010D5D8(&model->pose, &model->secondBuffer, model->extraMatrices);
        }
    }
}
