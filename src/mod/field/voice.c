/* needs: MOD_VOICE */
/*
 * Plays a recorded clip for each text box page that has none of its own
 * (docs/voice-mod.md). The clips are streams like the game's own in one file,
 * VOICE.PAK (tools/voice/pack_build.py), with an index per map. A clip is
 * started on the game's voice stream channel through the game's own driver
 * calls, so the driver times it, and whatever the game plays on that channel
 * takes it over. A page the game would leave by itself is held until its clip
 * has played; a button press leaves it as ever.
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
#define ADVANCE_FLAG 0x8F2    /* the game flag: complete pages advance */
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

extern u32 D_00239828;    /* the map in play */
extern u32 D_00239494;    /* the map being loaded */
extern u8 *D_00236E24;    /* the byte of page text being read */
extern u8 *D_00236E34;    /* the map's message data */
#ifdef MOD_VOICE_TEST
extern u8 *D_00236E28;    /* the game flags */
#endif
extern FieldPad *D_00239834;
extern u32 D_003F5F80[];  /* STZ.IDX in memory */
extern s32 D_004018EC;    /* first sector of GR2.STZ */

extern void MsgTick(void);
extern void MsgLayout(void);
extern void MsgClose(void);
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
extern u16 D_00236EA4; /* frames until the message closes itself */
extern void MsgSetMapData(u8 *block);
extern void MsgUpdate(void);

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
static s32 holding;        /* the game is asked to wait for a press */
static u32 lastOurs;       /* the last blank a clip of ours had the channel */

#ifdef MOD_VOICE_TEST
u32 voiceRequest;          /* a message id to open, for the test */
u32 voiceLayouts[64];      /* the offsets laid out, a ring */
u32 voiceLayoutCount;
u32 voiceScript;           /* or script to run, from the map's message data */
u32 voiceAuto;             /* set the advance flag, as cutscenes do */
u32 voiceGame;             /* a sound for the game to play on the voice channel */
extern void MsgPlayChannelSound(u8 channel, s16 sound, u8 volume);
extern s32 MsgRequest(u16 id, u8 flag);
extern s32 MsgRunScript(u8 *script, u8 box);

/* What happened, for the test, a ring. */
u32 voiceLog[256][4]; /* blank, kind | message << 16, value, window flags */
u32 voiceLogCount;

static void note(s32 kind, u32 value) {
    u32 *entry = voiceLog[voiceLogCount++ & 255];

    entry[0] = func_00260330();
    entry[1] = kind | gMsg.id << 16;
    entry[2] = value;
    entry[3] = gWin.flags | gWin.state << 16 | D_00239828 << 24;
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

/* Whether `playing` is still being loaded or heard. */
static s32 clipRunning(void) {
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

/* Game flags as they are, except that while a page is to be held MsgUpdate
 * reads the advance flag clear. */
/* hook: func_00192360 = modTestFlag */
s32 modTestFlag(s32 flag) {
    u32 caller = (u32)__builtin_return_address(0);

    if (holding && (flag & 0xFFFF) == ADVANCE_FLAG && caller > (u32)MsgUpdate && caller < (u32)MsgLayout) {
        return 0;
    }
    return func_00192360(flag);
}

/* hook: MsgTick = modMsgTick */
void modMsgTick(void) {
    static s32 held;
    s32 done, hidden = 0;
    u32 starts = voiceStatus.starts;

#ifdef MOD_VOICE_TEST
    if (voiceRequest != 0 && gMsg.id == 0) {
        modMsgClose(); /* a script of ours that is still waiting */
    }
    if (voiceRequest != 0 && MsgRequest(voiceRequest, 0) == 0) {
        voiceRequest = 0;
    }
    if (voiceScript != 0 && MsgRunScript(D_00236E34 + voiceScript, 0) == 0) {
        voiceScript = 0;
    }
    if (voiceGame != 0) {
        MsgPlayChannelSound(VOICE_CHANNEL, voiceGame, VOICE_VOLUME);
        voiceGame = 0;
    }
    if (voiceAuto != 0) {
        D_00236E28[ADVANCE_FLAG >> 3] |= 1 << (~ADVANCE_FLAG & 7);
        voiceAuto = 0;
    }
#endif
    done = gWin.state != WIN_CLOSED && (gWin.flags & WIN_PAGE_DONE);

    /* A page that would go on without the player waits for its clip; a press
     * lets it go. A page can be completed and left within one MsgTick, so
     * this is decided before it is complete. */
    if (playing != 0 && gWin.state != WIN_CLOSED && !(gWin.flags & WIN_CHOICE)
        && !(D_00239834->pressed & (PAD_A | PAD_B)) && clipRunning()) {
        holding = 1;
        hidden = gWin.flags & (WIN_NO_ARROW | WIN_AUTO);
        gWin.flags &= ~hidden;
    }
    /* area titles and the like close themselves after a count */
    if (playing != 0 && D_00236EA4 == 1 && clipRunning()) {
        D_00236EA4 = 2;
    }
    MsgTick();
    setLengths();
    if (holding) {
        if (gWin.state != WIN_CLOSED) {
            gWin.flags |= hidden;
        }
    }
    /* count the pages that are waiting only because of the clip */
    if (holding && gWin.state != WIN_CLOSED && (gWin.flags & WIN_PAGE_DONE)
        && ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || func_00192360(ADVANCE_FLAG))) {
        if (!held) {
            held = 1;
            voiceStatus.holds++;
            note('H', voiceStatus.offset);
        }
    } else if (held) {
        held = 0;
        note('R', voiceStatus.offset);
    }
    holding = 0;
    /* stop when the box goes, or the game moves on from the page */
    if (gWin.state == WIN_CLOSED || gMsg.id == MSG_NONE
        || (done && !(gWin.flags & WIN_PAGE_DONE) && voiceStatus.starts == starts)) {
        stop();
    }
}

/* hook: MsgSetMapData = modMsgSetMapData */
void modMsgSetMapData(u8 *block) {
    stop();
    MsgSetMapData(block);
    note('M', D_00239828 | D_00239494 << 16);
    /* read the new map's index while it is loading, so that no page waits
     * for the disc (loadIndex is tried again at a page if this fails) */
    if (block != NULL) {
        loadIndex(D_00239494);
    }
}
