/* needs: MOD_VOICE */
/*
 * Plays a recorded clip for each text box page that has none of its own
 * (docs/voice-mod.md). The clips are streams like the game's own in one file,
 * VOICE.PAK (tools/voice/pack_build.py), with an index per map. A clip is
 * started on the game's voice stream channel through the game's own driver
 * calls, so the driver times it, and whatever the game plays on that channel
 * takes it over.
 */
#include "common.h"
#include "field_msg.h"
#include "sd.h"

#define sdSoundTable D_004018E8 /* GR2.IDX, by its address */
extern SdSound *D_004018E8;

#define VOICE_CHANNEL 1      /* the stream channel of the game's voices */
#define VOICE_VOLUME 248     /* what the scripts give their voice lines */
#define VOICE_HANDLE 0x564F4943
#define STREAM_KEY 0x7FE     /* a stream number the disc does not use */
#define STREAM_SLOT 1022     /* two spare entries at the end of STZ.IDX */
#define SECTOR 2048
#define INDEX_SECTORS 6
#define MAX_ENTRIES (INDEX_SECTORS * SECTOR / 8)
#define MAX_SOUND 7000
#define PACK_MAGIC 0x31505647 /* "GVP1" */

/* the pack's first two sectors */
typedef struct {
    u32 magic;
    u32 maps;
    u32 clips;
    u32 entries;
    struct {
        u16 map;
        u16 entries;
        u32 sector;
    } map[255];
} PackHeader;

/* one page: its layout may start at lo to lo + span, offsets from the map's
 * message data */
typedef struct {
    u32 where; /* lo | span << 20 */
    u32 clip;  /* sector in the pack | sectors << 20 */
} PackEntry;

extern u32 D_00239828;    /* the map in play */
extern u8 *D_00236E24;    /* the byte of page text being read */
extern u8 *D_00236E34;    /* the map's message data */
extern FieldPad *D_00239834;
extern u32 D_003F5F80[];  /* STZ.IDX in memory */
extern s32 D_004018EC;    /* first sector of GR2.STZ */

extern void MsgTick(void);
extern void MsgLayout(void);
extern void MsgClose(void);
extern s32 func_002754C8(char *path, u32 *info);                              /* fsFind */
extern s32 func_00275340(char *path, void *to, s32 first, s32 sectors);      /* fsReadPart */
extern s32 func_0027BB50(s32 channel);                                        /* sdFindStream */
extern s32 func_00274FD0(s32 command, s32 a, s32 b, s32 c);                   /* iopCommand */
extern s32 func_00260330(void);                                               /* vblankCount */

#define sdSetVolume (*(s32 (**)(void *))0x10221C)

static char PACK_NAME[] = "VOICE.PAK";

/* What the mod is doing, for tools/mod_voice_test.py. */
struct {
    u32 magic;
    u32 map;     /* of the loaded index */
    u32 offset;  /* of the last layout */
    u32 clip;    /* entry.clip of the last clip started */
    u32 playing; /* 1 while one is */
    u32 starts;
    u32 stops;
    u32 started; /* vblank counts */
    u32 stopped;
    s32 error;   /* last failure of sdPrepare */
} voiceStatus = { PACK_MAGIC };

static u8 pack[INDEX_SECTORS * SECTOR] __attribute__((aligned(64)));
static s32 packSector;     /* on the disc; 0: not looked for, -1: none */
static s32 entryCount;     /* of the map's index in `pack` */
static s32 indexMap = -1;
static u32 playing;        /* entry.clip, 0: none */
static s32 soundNumber;    /* the empty record of the sound table used */

#ifdef MOD_VOICE_TEST
u32 voiceRequest;          /* a message id to open, for the test */
u32 voiceLayouts[64];      /* the offsets laid out, a ring */
u32 voiceLayoutCount;
extern s32 MsgRequest(u16 id, u8 flag);
#endif

static void stop(void) {
    if (playing != 0) {
        sdStop(VOICE_HANDLE); /* nothing to do if the game has taken it over */
        playing = 0;
        voiceStatus.playing = 0;
        voiceStatus.stops++;
        voiceStatus.stopped = func_00260330();
    }
}

/* Reads the map's index; returns 0 to be tried again at the next page. */
static s32 loadIndex(s32 map) {
    PackHeader *header = (PackHeader *)pack;
    u32 info[2];
    u32 i;

    if (packSector == 0) {
        packSector = -1;
        if (func_002754C8(PACK_NAME, info) >= 0) {
            packSector = info[0];
        }
    }
    entryCount = 0;
    indexMap = -1;
    if (packSector < 0 || func_00275340(PACK_NAME, pack, 0, 2) != 2) {
        return 0;
    }
    if (header->magic != PACK_MAGIC) {
        packSector = -1; /* not a pack: don't read it again */
        return 0;
    }
    for (i = 0; i < header->maps && i < 255; i++) {
        if (header->map[i].map == map) {
            u32 count = header->map[i].entries;
            u32 sector = header->map[i].sector;
            s32 sectors = (count * sizeof(PackEntry) + SECTOR - 1) / SECTOR;

            if (count > MAX_ENTRIES || func_00275340(PACK_NAME, pack, sector, sectors) != sectors) {
                return 0;
            }
            entryCount = count;
            break;
        }
    }
    indexMap = map;
    voiceStatus.map = map;
    return 1;
}

/* The clip of the page whose layout starts at `offset`, or 0. */
static u32 find(u32 offset) {
    PackEntry *entry = (PackEntry *)pack;
    s32 low = 0, high = entryCount;

    while (low < high) {
        s32 middle = (low + high) / 2;
        u32 first = entry[middle].where & 0xFFFFF;

        if (offset < first) {
            high = middle;
        } else if (offset > first + (entry[middle].where >> 20)) {
            low = middle + 1;
        } else {
            return entry[middle].clip;
        }
    }
    return 0;
}

/* Whether the box's text is from the map's messages: the game also makes
 * messages up as it runs (a number, a list, a built-in one). */
static s32 fromMap(void) {
    return gMsg.id != 0x1FFF && gMsg.id != 0xC000 && gMsg.id != 0xEF00;
}

/* An unused record of the sound table, to describe the clip's stream. */
static s32 freeSound(void) {
    s32 i;

    for (i = MAX_SOUND - 1; i > 0; i--) {
        if ((sdSoundTable[i].type & 0x7F) == 0) {
            return i;
        }
    }
    return 0;
}

static void start(u32 clip) {
    struct {
        s32 handle, sound, volume, pan;
    } request;
    SdSound *sound;
    s32 other, saved, result;

    stop();
    other = func_0027BB50(VOICE_CHANNEL);
    if (other != -1 && other != VOICE_HANDLE) {
        return; /* the game is playing a voice of its own */
    }
    if (soundNumber == 0) {
        soundNumber = freeSound();
        if (soundNumber == 0) {
            return;
        }
    }
    sound = &sdSoundTable[soundNumber];
    sound->type = 4;
    sound->attr = 15; /* voice */
    sound->bank = VOICE_CHANNEL;
    sound->u.key = STREAM_KEY;
    /* the driver finds a stream by number, as (entry's sector, next one's
     * less that) from the start of GR2.STZ */
    D_003F5F80[STREAM_SLOT] = (u32)STREAM_KEY << 20;
    D_003F5F80[STREAM_SLOT + 1] = clip >> 20;
    saved = D_004018EC;
    D_004018EC = packSector + (clip & 0xFFFFF);
    request.handle = VOICE_HANDLE;
    request.sound = soundNumber;
    request.volume = 0;
    request.pan = 0;
    result = sdPrepare(&request);
    D_004018EC = saved;
    if (result != 0) {
        voiceStatus.error = result;
        return;
    }
    request.volume = VOICE_VOLUME;
    sdSetVolume(&request); /* {handle, volume, fade time} */
    /* the IOP keeps a channel's last volume, and the driver only sends one
     * that changes */
    func_00274FD0(0x234, VOICE_CHANNEL, 10000, 0);
    request.sound = soundNumber;
    sdPlay(&request); /* starts it as soon as it has loaded */
    playing = clip;
    voiceStatus.clip = clip;
    voiceStatus.playing = 1;
    voiceStatus.starts++;
    voiceStatus.started = func_00260330();
}

/* hook: MsgLayout = modMsgLayout */
void modMsgLayout(void) {
    u32 offset = D_00236E24 - D_00236E34;
    s32 map = D_00239828;

#ifdef MOD_VOICE_TEST
    voiceLayouts[voiceLayoutCount++ & 63] = offset;
#endif
    voiceStatus.offset = offset;
    if (fromMap() && (map == indexMap || loadIndex(map))) {
        u32 clip = find(offset);

        if (clip != 0 && clip != playing) {
            start(clip);
        }
    }
    MsgLayout();
}

/* hook: MsgClose = modMsgClose */
void modMsgClose(void) {
    stop();
    MsgClose();
}

/* hook: MsgTick = modMsgTick */
void modMsgTick(void) {
    /* the player is about to dismiss a finished page (MsgUpdate's test) */
    s32 dismiss = gWin.state != WIN_CLOSED
        && (gWin.flags & (WIN_PAGE_DONE | WIN_NO_ARROW | WIN_AUTO | WIN_TIMER | WIN_CHOICE)) == WIN_PAGE_DONE
        && (D_00239834->pressed & (PAD_A | PAD_B)) != 0;

#ifdef MOD_VOICE_TEST
    if (voiceRequest != 0 && MsgRequest(voiceRequest, 0) == 0) {
        voiceRequest = 0;
    }
#endif
    MsgTick();
    if (gWin.state == WIN_CLOSED || gMsg.id == MSG_NONE || (dismiss && !(gWin.flags & WIN_PAGE_DONE))) {
        stop();
    }
}
