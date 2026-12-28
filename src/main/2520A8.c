#include "common.h"

extern void memset(s32 *, s32, s32);
extern s32 D_401B20;

typedef struct {
    s32 words[15];
} Info;

typedef struct {
    u8 unk0[0x10];
    Info *info;
} Node;

typedef struct {
    Node *node;
} Disc;

typedef struct {
    s32 unk0;
    s32 size;
    s32 unk8;
    s32 count;
    u8 unk10[8];
    char name[0x20];
    Disc *file;
    Info info;
    void *arc;
} Entry;

extern Entry sndBgmChannels[];

void func_002520A8(void) {
    memset((s32 *)sndBgmChannels, 0, 0x83C0);
    memset(&D_401B20, 0, 0x300);
}

extern s32 D_002E6518;
extern void func_002520A8(void);
extern void EffSpawnModelEffects(void *);
extern void *func_0025F090(s32);
extern char *strcpy(char *, const char *);
extern Disc *func_00255330(const char *, s32);
extern s32 func_00255538(Disc *, s32, void *);
extern void func_00254D90(Disc *);
extern void *memcpy(void *, const void *, u32);

/* Load an archive's table of contents. */
s32 func_002520E0(s32 n, const char *name, s32 unused, s32 count) {
    u8 *buffer;

    if (D_002E6518 != 0) {
        func_002520A8();
        D_002E6518 = 0;
    }
    if (sndBgmChannels[n].arc != 0) {
        EffSpawnModelEffects(sndBgmChannels[n].arc);
    }
    strcpy(sndBgmChannels[n].name, name);
    sndBgmChannels[n].file = func_00255330(name, 0);
    if (sndBgmChannels[n].file == 0) {
        return -1;
    }
    sndBgmChannels[n].size = count * 8 + 0x10;
    buffer = func_0025F090(((count * 8 + 0x80F) >> 11 << 11) + 0x800);
    if (func_00255538(sndBgmChannels[n].file, (sndBgmChannels[n].size + 0x7FF) >> 11, buffer) != 0) {
        EffSpawnModelEffects(buffer);
        func_00254D90(sndBgmChannels[n].file);
        return -1;
    }
    {
        Info *info = &sndBgmChannels[n].info;
        *info = *sndBgmChannels[n].file->node->info;
    }
    func_00254D90(sndBgmChannels[n].file);
    sndBgmChannels[n].arc = func_0025F090(sndBgmChannels[n].size);
    memcpy(sndBgmChannels[n].arc, buffer, sndBgmChannels[n].size);
    EffSpawnModelEffects(buffer);
    sndBgmChannels[n].count = count;
    return 0;
}
