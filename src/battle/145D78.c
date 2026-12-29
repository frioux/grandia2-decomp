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
extern s32 *btlWorkBuffer[];
extern PoseTable *btlHandoff;
extern Party *btlChrRecords;
extern Item *gItems;
extern s32 ArchiveRead(s32, s32, void *);
extern u8 *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc();
extern void BtlTexListLoadPack(void *, void *);
extern void *BattleAlloc(s32);
extern void BtlChunkUnpack(u8 **, void *);
extern void ModelTexIdAdd(void *, u32);
extern void ModelSwapNode(void **, void **, void *);

void BtlChrModelLoad(Model *model) {
    u8 *stream;
    u8 *second;
    u8 *third;
    Node *node;
    u32 i;
    if (btlStartMode == 0) {
        if (ArchiveRead(9, model->id - 1, btlWorkBuffer[0]) == 0) {
            return;
        }
        stream = PackEntry(btlWorkBuffer[0], 0);
        model->main = BtlChunkUnpackAlloc(&stream);
        model->pose = BtlChunkUnpackAlloc(&stream);
        BtlTexListLoadPack(btlWorkBuffer[0], model->main);
    } else {
        PoseEntry *entry = btlHandoff->entry;
        s32 j;
        for (j = 0; j < btlHandoff->count; j++, entry++) {
            if (entry->id == model->id) {
                break;
            }
        }
        model->main = entry->main;
        model->pose = entry->pose;
    }
    if (ArchiveRead(4, (model->id - 1) * 16, btlWorkBuffer[0]) == 0) {
        return;
    }
    second = PackEntry(btlWorkBuffer[0], 0);
    model->motion = BtlChunkUnpackAlloc(&second);
    model->texture = PackEntryCopy(btlWorkBuffer[0], 1);
    second = PackEntry(btlWorkBuffer[0], 2);
    model->secondMotion = BtlChunkUnpackAlloc(&second);
    model->secondTexture = PackEntryCopy(btlWorkBuffer[0], 3);
    if (model->id == 1) {
        if (btlStartMode == 0) {
            if (ArchiveRead(4, 5, btlWorkBuffer[0]) == 0) {
                return;
            }
        } else {
            switch (gItems[btlChrRecords->weapon].kind) {
                case 1:
                    if (ArchiveRead(4, 7, btlWorkBuffer[0]) == 0) {
                    return;
                }
                    break;
                case 0xE:
                    if (ArchiveRead(4, 6, btlWorkBuffer[0]) == 0) {
                    return;
                }
                    break;
                default:
                    if (ArchiveRead(4, 5, btlWorkBuffer[0]) == 0) {
                    return;
                }
                    break;
            }
        }
        third = PackEntry(btlWorkBuffer[0], 0);
        model->extra = BtlChunkUnpackAlloc(&third);
        model->buffer = BattleAlloc(0x2800);
        BtlChunkUnpack(&third, model->buffer);
    } else
        if (model->id == 7) {
        if ((btlStartMode != 0) && (gItems[btlChrRecords->secondWeapon].kind == 0x12)) {
            if (ArchiveRead(4, 0x65, btlWorkBuffer[0]) == 0) {
                return;
            }
        } else {
            if (ArchiveRead(4, 0x66, btlWorkBuffer[0]) == 0) {
                return;
            }
        }
        third = PackEntry(btlWorkBuffer[0], 0);
        model->extra = BtlChunkUnpackAlloc(&third);
        model->buffer = BattleAlloc(0xC00);
        BtlChunkUnpack(&third, model->buffer);
    } else {
        third = PackEntry(btlWorkBuffer[0], 4);
        model->extra = BtlChunkUnpackAlloc(&third);
        {
            u8 *saved = third;

            model->buffer = BtlChunkUnpackAlloc(&third);
            if (model->extraMatrices != 0) {
                if (model->id == 3) {
                    u32 *part;

                    third = PackEntry(btlWorkBuffer[0], 5);
                    part = BtlChunkUnpackAlloc(&third);
                    model->secondBuffer = part;
                    *part &= 0xFFFFFFF8;
                } else {
                    third = saved;
                    model->secondBuffer = BtlChunkUnpackAlloc(&third);
                }
            }
        }
    }
    BtlTexListLoadPack(btlWorkBuffer[0], model->extra);
    node = model->nodePointer = model->nodes;
    for (i = 0; i < model->main->count; i++) {
        *(node++) = model->main->nodes[i];
    }
    for (i = 0; i < model->extra->count; i++) {
        *(node++) = model->extra->nodes[i];
    }
    model->nodeCount = model->main->count + model->extra->count;
    ModelTexIdAdd(model->buffer, model->main->count);
    ModelSwapNode(&model->pose, &model->buffer, model->matrices);
    if (model->extraMatrices != 0) {
        ModelTexIdAdd(model->secondBuffer, model->main->count);
        if (model->id != 3) {
            ModelSwapNode(&model->pose, &model->secondBuffer, model->extraMatrices);
        }
    }
}
