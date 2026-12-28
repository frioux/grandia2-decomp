#include "common.h"

typedef struct {
    s16 key;
    u16 value;
} Entry17FBD0;
typedef struct {
    s32 count;
    Entry17FBD0 entries[0x100];
} Table17FBD0;
extern Table17FBD0 D_00237248;



s32 func_0019C5F8(void) {
    s32 i;
    Table17FBD0 *t = &D_00237248;

    for (i = 0; i < t->count; i++) {
        t->entries[i].key = -1;
        t->entries[i].value = 0;
    }
    return 0;
}

typedef struct  {
    s32 handle;
    s8 state;
    s8 type;
    u8 attr;
    s8 sample;
    s16 voice;
    s16 bank;
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;
    s32 fadeIndex;
    s32 sound;
    s32 gain;
    s32 target;
    s32 duration;
    s32 position;
    s32 pitch;
    s32 doppler;
    u8 unk3C[0x24];
    s32 core;
    s32 userVolume;
} SdHandle;
typedef struct  {
    s8 type;
    u8 attr;
    s8 bank;
    u8 sample;
    union  {
        u32 key;
        struct  {
            u16 duration;
            s16 volume;
        } s;
    } u;
} SdSound;
typedef struct  {
    s8 state;
    s8 type;
    u8 unk2;
    u8 result;
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;
extern SdSound *sdSoundTable;
extern SdHandle *sdFindHandle(s32 handle);

typedef struct  {
    u16 id;
    u8 flags;
    u8 savedPortrait;
    u8 savedWait;
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;
    u8 *script;
} MsgState;
typedef struct  {
    u8 state;
    u8 unk1;
    u16 flags;
    u16 x;
    u16 line;
    u8 rect[4];
    u8 prevX;
    u8 prevLine;
    u8 hasHighlight;
    u8 choice;
    u8 choiceCount;
    u8 pad11[3];
    f32 timer;
    u8 *text;
    u8 *scriptReturn[2];
    u8 *choiceText;
} MsgWindow;
typedef struct  {
    u8 kind;
    u8 flags;
    u8 unk2;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
    u8 pad7;
    u16 width;
    u8 speed;
    u8 padB;
} MsgBox;
typedef struct  {
    u8 face;
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;
    u8 named;
    u16 nameLength;
} MsgPortrait;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;
typedef struct  {
    s8 used;
    u8 flags;
    s16 sound;
    s8 unk4;
    s8 unk5;
    u16 unk6;
} SndSlot;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 count;
    SndSlot *slots;
    s32 unk10;
    struct  {
        s16 sound;
        s16 unk2;
    } voices[16];
} SndManager;
typedef struct  {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;
extern MsgState D_00236CC0;
extern MsgWindow D_00236CE8;
extern MsgChannel D_00236D28[11];
extern MsgBox D_00236CD0[2];
extern MsgPortrait D_00236D10[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *func_0019C260(void);
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
typedef struct  {
    s32 unk0;
    s32 sound;
    union {
        s16 *data;
        u8 bytes[4];
    } source;
    s32 unkC;
} Request;
extern SndManager D_00237238;
extern char D_0023FFA8[];
extern s32 D_0023A34C;

void func_0019C808(s16);
void *func_001CEE38(s32);
s32 func_00207BD8(s32 file, s32 sectors, void *buffer);
s32 func_00207D00(char *name, s32 disc);
void *func_00208AE0(s32 size);

s32 func_0019C648(void) {
    Request unused;
    s32 size;
    s32 sectors;
    s32 i;
    s32 file = func_00207D00(D_0023FFA8, D_0023A34C);
    if (file != 0) {
        s16 *data;
        Request r;
        (*((void (**)(s32, s32 *)) 0x100354))(file, &size);
        (*((s32 (**)(s32, s32 *)) 0x100350))(file, &sectors);
        data = (*((s16 *(**)(s32)) 0x1017A8))(sectors << 11);
        func_00207BD8(file, sectors, data);
        (*((void (**)(s32)) 0x100308))(file);
        r.sound = *data;
        r.unk0 = 0;
        r.source.data = data; /* through a union, or the stores come out in another order */
        r.unkC = 0;
        ((void (*)(Request *)) (*((s32 *) 0x102248)))(&r);
        (*((void (**)(void)) 0x102250))();
        (*((void (**)(s16 *)) 0x101798))(data);
    }
    for (i = 0; i < 4; i++) {
        u8 *member = func_001CEE38(i);
        if (member != 0) {
            func_0019C808(*((s16 *) (member + 2)));
        }
    }
    D_00237238.unk0 = 0;
    D_00237238.unk4 = (s32) func_00208AE0(0x1B00);
    D_00237238.slots = func_00208AE0(0x800);
    D_00237238.count = 0x40;
    for (i = 0; i < 0x100; i++) {
        SndSlot *slot = &D_00237238.slots[i];
        slot->used = 0;
        slot->flags = 0;
        slot->sound = 0;
        slot->unk4 = 0;
        slot->unk5 = 0;
        slot->unk6 = 0;
    }
    {
        SndManager *m = &D_00237238;

        m->unk10 = 0x10;
        for (i = 0; i < 16; i++) {
            m->voices[i].sound = -1;
            m->voices[i].unk2 = 0;
        }
    }
    return 0;
}
