#include "common.h"

typedef struct {
    s32 data[32];
} S209C98Block;

typedef struct {
    S209C98Block head;
} S209C98Head;

typedef struct {
    u8 pad0[0x2C];
    void *tree;
    s16 count;
} S209C98;

extern S209C98 *MdlPoolAllocModel(void);
extern void *ChrModelCloneParts(void *);
extern s32 ChrModelCountParts(void *);

S209C98 *ChrModelClone(S209C98 *src) {
    S209C98 *obj = MdlPoolAllocModel();
    void *tree = ChrModelCloneParts(src->tree);
    s32 unused[4];

    *(S209C98Block *)obj = *(S209C98Block *)src;
    obj->tree = tree;
    obj->count = ChrModelCountParts(tree);
    return obj;
}
