/*
 * The voice mod's clip player, shared by the field and battle programs
 * (src/mod/<program>/voice.c; docs/voice-mod.md). The clips are streams like
 * the game's own in one file, VOICE.PAK (tools/voice/pack_build.py), with an
 * index per map. A clip is started on the game's voice stream channel through
 * the game's own driver calls, so the driver times it, and whatever the game
 * plays on that channel takes it over.
 *
 * Each program includes this once and gets its own copy and state. The field
 * program stays in memory under a battle; the battle program is loaded afresh
 * for each. A test build
 * (MOD_VOICE_TEST) defines NOTE_MESSAGE and NOTE_WINDOW first, two words that
 * go into the log with each event.
 */
#ifndef MOD_VOICE_H
#define MOD_VOICE_H

#include "common.h"
#include "sd.h"

#define sdSoundTable D_004018E8 /* GR2.IDX, by its address */
extern SdSound *D_004018E8;

/* The sound driver, through the main executable's table at 0x102200. */
#ifndef sdPrepare
#define sdPrepare (*(s32 (**)(void *))0x102220)
#define sdGetStatus (*(s32 (**)(s32, SdStatus *))0x10222C)
#define sdPlay (*(s32 (**)(void *))0x102238)
#define sdStop (*(void (**)(s32))0x102240)
#define SD_LOADING 1
#define SD_PLAYING 3
/* What the sound driver reports about a handle. */
typedef struct {
    s8 state; /* SD_* */
    s8 type;
    u8 unk2;
    u8 result; /* 10 or 11 when ended */
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;
#endif
#define sdSetVolume (*(s32 (**)(void *))0x10221C)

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
/* a sector of a clip is 3584 samples at 22050 Hz, 9.75 vertical blanks */
#define SECTOR_BLANKS 10
#define HOLD_MARGIN 60        /* blanks a page is held past its clip's length */
#define GUARD_BLANKS 120      /* these two: see setLengths */
#define SETTLE_BLANKS 30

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

extern u32 D_003F5F80[];  /* STZ.IDX in memory */
extern s32 D_004018EC;    /* first sector of GR2.STZ */
extern s32 func_002754C8(char *path, u32 *info);                              /* fsFind */
extern s32 func_00275340(char *path, void *to, s32 first, s32 sectors);      /* fsReadPart */
extern s32 func_0027BB50(s32 channel);                                        /* sdFindStream */
extern SdHandle *func_0027BAB0(s32 handle);                                   /* sdFindHandle */
extern struct {
    u8 pad0[0x40];
    struct {
        u8 state;
        u8 pad1[3];
        s32 duration;
    } channel[2];
} *D_004017A0; /* the IOP's state as copied to the EE */
extern s32 func_00274FD0(s32 command, s32 a, s32 b, s32 c);                   /* iopCommand */
extern s32 func_00260330(void);                                               /* vblankCount */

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
    u32 holds;   /* pages held for their clip */
    u32 loadBlanks; /* the longest an index load took */
    u32 loads;
} voiceStatus = { PACK_MAGIC };

static u8 pack[INDEX_SECTORS * SECTOR] __attribute__((aligned(64)));
static s32 packSector;     /* on the disc; 0: not looked for, -1: none */
static s32 entryCount;     /* of the map's index in `pack` */
static s32 indexMap = -1;
static u32 playing;        /* entry.clip, 0: none */
static s32 soundNumber;    /* the empty record of the sound table used */
static u32 deadline;       /* the blank after which `playing` holds nothing */
static u32 lastOurs;       /* the last blank a clip of ours had the channel */

#ifdef MOD_VOICE_TEST
/* What happened, for the test, a ring. */
u32 voiceLog[256][4]; /* blank, kind | message << 16, value, window */
u32 voiceLogCount;

static void note(s32 kind, u32 value) {
    u32 *entry = voiceLog[voiceLogCount++ & 255];

    entry[0] = func_00260330();
    entry[1] = kind | NOTE_MESSAGE << 16;
    entry[2] = value;
    entry[3] = NOTE_WINDOW;
}
#else
#define note(kind, value)
#endif

static void stop(void) {
    if (playing != 0) {
        sdStop(VOICE_HANDLE); /* nothing to do if the game has taken it over */
        playing = 0;
        voiceStatus.playing = 0;
        voiceStatus.stops++;
        voiceStatus.stopped = func_00260330();
        note('P', voiceStatus.offset);
    }
}

/* Reads the map's index; returns 0 to be tried again at the next page. */
static s32 readIndex(s32 map) {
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

static s32 loadIndex(s32 map) {
    u32 before = func_00260330();
    s32 result = readIndex(map);
    u32 blanks = func_00260330() - before;

    voiceStatus.loads++;
    if (blanks > voiceStatus.loadBlanks) {
        voiceStatus.loadBlanks = blanks;
    }
    if (result || blanks) {
        note('I', blanks | map << 16);
    }
    return result;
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
        note('B', other);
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
    /* The driver takes a stream's length from the IOP's copy of the channel,
     * which may still show what was on it before, and cuts the clip off
     * there. Keep it from doing that; setLengths gives it the right one. */
    {
        SdHandle *h = func_0027BAB0(VOICE_HANDLE);

        h->voice = 1; /* the length is taken */
        h->duration = -1;
    }
    request.volume = VOICE_VOLUME;
    sdSetVolume(&request); /* {handle, volume, fade time} */
    /* the IOP keeps a channel's last volume, and the driver only sends one
     * that changes */
    func_00274FD0(0x234, VOICE_CHANNEL, 10000, 0);
    request.sound = soundNumber;
    sdPlay(&request); /* starts it as soon as it has loaded */
    playing = clip;
    deadline = func_00260330() + (clip >> 20) * SECTOR_BLANKS + HOLD_MARGIN;
    note('S', voiceStatus.offset);
    voiceStatus.clip = clip;
    voiceStatus.playing = 1;
    voiceStatus.starts++;
    voiceStatus.started = func_00260330();
}

/* Whether `playing` is still being loaded or heard. */
static s32 __attribute__((unused)) clipRunning(void) {
    SdStatus status;

    status.state = 0;
    status.result = 0;
    sdGetStatus(VOICE_HANDLE, &status);
    return status.state >= SD_LOADING && status.state <= SD_PLAYING && status.result < 10
        && (s32)(deadline - func_00260330()) > 0;
}

/* Some blanks after a clip starts the IOP's copy of the channel is of its
 * stream: give the driver its length, so that it ends at its end and not after
 * the silence that fills its sectors.
 *
 * The same stale length reaches a stream of the game's that takes the channel
 * while a clip of ours is on it, and would cut its line short. For a while
 * afterwards, keep that one's length at what the IOP reports now. */
static void setLengths(void) {
    u32 now = func_00260330();
    s32 handle;

    if (playing != 0) {
        lastOurs = now;
    }
    if (lastOurs == 0 || now - lastOurs > GUARD_BLANKS) {
        return;
    }
    handle = func_0027BB50(VOICE_CHANNEL);
    if (handle != -1 && (handle != VOICE_HANDLE || now - voiceStatus.started > SETTLE_BLANKS)) {
        SdHandle *h = func_0027BAB0(handle);

        if (h->voice == 1) {
            h->duration = D_004017A0->channel[VOICE_CHANNEL].duration;
        }
    }
}

#endif
