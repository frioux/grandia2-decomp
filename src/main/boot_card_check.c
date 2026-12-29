/*
 * The memory card check at boot: whether either port has a card with room for
 * a save, and the alert picture shown until the player goes on or puts one in.
 */
#include "card.h"
#include "system.h"

/* what sysCheckCardSpace says of a port; the pictures of the alert are in the
 * same order */
#define BOOT_CARD_NONE 0
#define BOOT_CARD_PORT1 1 /* there is room */
#define BOOT_CARD_PORT2 2
#define BOOT_CARD_BOTH 3
#define BOOT_CARD_FULL 8

typedef struct {
    u8 unk0[0x10];
    u32 buttons;
} PadButtons;

typedef struct {
    s32 port1;
    s32 port2;
} CardSlotState;

typedef struct {
    u8 b[0x14];
} SpriteAnim;

typedef struct {
    f32 x, y;
    s32 unk8;
    f32 sx, sy;
    s32 angle;
    void *list;
    SpriteAnim *animation;
} AlertSprite;

extern CardSlotState sysCardSlotState;
extern s32 sysCardSlotStateChanged;
extern void *sysAlertTextureBuffer;
extern u8 sysAlertTexMemList[];
extern u8 sysAlertTexNames[][0xC];
extern u8 sysAlertTexlist[];
extern SpriteAnim sysAlertSpriteAnims[];
extern AlertSprite sysAlertSprite;

extern char D_003FA8F8[], D_003FA908[], D_003FA920[], D_003FA938[], D_003FA940[];
extern char D_003FA950[], D_003FA958[], D_003FA968[], D_003FA978[], D_003FA988[];

extern void *memset(void *memory, s32 value, u32 size);
extern s32 printf(const char *format, ...);
extern s32 mcGetDiskInfo(s32 port, CardDiskInfo *info);
extern s32 mcFindFile(s32 port, const char *name);
extern void mcInit(s32, s32, s32, s32);
extern void mcStat(s32);
extern void mcCheckSync(void);
extern void mcSetCompleteCallback(void *function);
extern s32 syCblCheckBroadcast(void);
extern PadButtons *padGetPeripheral(void *owner);
extern void njInitVertexBuffer(s32, s32, s32, s32, s32);
extern void njSetAspect(f32 x, f32 y);
extern void njSetBackColor(s32, s32, s32);
extern void njWaitVSync(void);
extern void njInitTexture(void *memory, s32 count);
extern void njInitTextureBuffer(void *buffer, s32 size);
extern void njSetTextureName(void *name, void *file, s32 index, s32 attributes);
extern s32 njLoadTexture(void *list);
extern void njExitTexture(void);
extern void njSetTexture(void *list);
extern void njDrawSprite2D(AlertSprite *sprite, s32 index, s32 flags, f32 priority);

void initAlert(void);
void exitAlert(void);
void func_00250C18(s32 result);
void drawAlert(s32 index);

/* What a port holds: no card, one with no room, or one a save fits on. */
s32 sysCheckCardSpace(s32 port) {
    CardDiskInfo info;
    s32 result;

    memset(&info, 0, sizeof(info));
    result = mcGetDiskInfo(port, &info);
    if (result == -0xFD) {
        return BOOT_CARD_FULL;
    }
    if (result != 0) {
        return BOOT_CARD_NONE;
    }
    printf(D_003FA8F8, info.roomClusters >> 1);
    if (info.roomClusters >> 1 <= 0x40) {
        if (mcFindFile(port, D_003FA908) != 0) {
            goto found;
        }
    }
    return BOOT_CARD_FULL;
found:
    return port == 0 ? BOOT_CARD_PORT1 : BOOT_CARD_PORT2;
}

/* A card went in (event 1) or out (2). */
s32 sysCardEventCallback(s32 port, s32 event, s32 result) {
    if (event == 1) {
        if (result == CARD_ERR_DISCONNECTED) {
            ((s32 *)&sysCardSlotState)[port] = BOOT_CARD_FULL;
        } else {
            ((s32 *)&sysCardSlotState)[port] = sysCheckCardSpace(port);
        }
        sysCardSlotStateChanged = 1;
    }
    if (event == 2) {
        sysCardSlotStateChanged = 1;
        ((s32 *)&sysCardSlotState)[port] = BOOT_CARD_NONE;
    }
    return 0;
}

/* The two ports' states taken together. */
s32 sysCardCheckResult(void) {
    if (sysCardSlotState.port1 != BOOT_CARD_FULL && sysCardSlotState.port2 != BOOT_CARD_FULL) {
        if (sysCardSlotState.port1 == BOOT_CARD_NONE && sysCardSlotState.port2 == BOOT_CARD_NONE) {
            return BOOT_CARD_NONE;
        }
        if (sysCardSlotState.port1 == BOOT_CARD_PORT1) {
            if (sysCardSlotState.port2 == BOOT_CARD_PORT2) {
                return BOOT_CARD_BOTH;
            }
            goto one;
        }
        if (sysCardSlotState.port2 == BOOT_CARD_PORT2) {
            return BOOT_CARD_PORT2;
        }
        goto full;
    one:
        return BOOT_CARD_PORT1;
    }
full:
    return BOOT_CARD_FULL;
}

/* The boot's check: shows the alert until buttons 4 or 8 are held or a card
 * with room is there. */
void checkSaveArea(void) {
    s32 result;
    PadButtons *pad;

    printf(D_003FA920);
    mcSetCompleteCallback(sysCardEventCallback);
    mcInit(0, 0, 0, 0);
    if (sysCardCheckResult() != BOOT_CARD_FULL) {
        initAlert();
        njSetBackColor(0, 0, 0);
        result = sysCardCheckResult();
        func_00250C18(result);
        goto top;
    changed:
        func_00250C18(result);
        printf(D_003FA938, sysCardSlotState.port1, sysCardSlotState.port2);
        sysCardSlotStateChanged = 0;
    frame:
        drawAlert(result);
        if (pad->buttons & 4) {
            goto quit;
        }
        if (pad->buttons & 8) {
            goto quit;
        }
        {
            njWaitVSync();
        top:
            mcStat(0);
            pad = padGetPeripheral(0);
            if (sysCardSlotStateChanged == 0) {
                goto frame;
            }
            result = sysCardCheckResult();
            if (result != BOOT_CARD_FULL) {
                goto changed;
            }
        }
    quit:
        exitAlert();
    }
    mcSetCompleteCallback(0);
    mcCheckSync();
}

/* Loads the four alert pictures, with the aspect set for the broadcast
 * standard. */
void initAlert(void) {
    f32 aspect;

    printf(D_003FA940);
    { /* a switch compiles to another order of tests */
        s32 standard = syCblCheckBroadcast();

        if (standard == 1) {
            goto one;
        }
        if (standard == 0) {
            goto zero;
        }
        if (standard == 2) {
            goto two;
        }
        goto done;
    one:
        aspect = 1.0f;
        goto done;
    zero:
        aspect = 0.91f;
        goto done;
    two:
        aspect = 1.09f;
    done:;
    }
    njSetAspect(1.0f, aspect);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    gdFsChangeDir(D_003FA950);
    njInitTexture(sysAlertTexMemList, 0x80);
    sysAlertTextureBuffer = memAlloc(0x200080);
    njInitTextureBuffer(sysAlertTextureBuffer, 0x200080);
    njSetTextureName(sysAlertTexNames[0], D_003FA958, 0, 0x800000);
    njSetTextureName(sysAlertTexNames[1], D_003FA968, 1, 0x800000);
    njSetTextureName(sysAlertTexNames[2], D_003FA978, 2, 0x800000);
    njSetTextureName(sysAlertTexNames[3], D_003FA988, 3, 0x800000);
    if (njLoadTexture(sysAlertTexlist) == -1) {
        memFree(sysAlertTextureBuffer);
        njExitTexture();
    } else {
        memFree(sysAlertTextureBuffer);
        njSetTexture(sysAlertTexlist);
    }
}

void exitAlert(void) {
    njExitTexture();
}

void func_00250C18(s32 result) {
}

void drawAlert(s32 index) {
    sysAlertSprite.x = 64.0f;
    sysAlertSprite.y = 24.0f;
    sysAlertSprite.sx = 1.0f;
    sysAlertSprite.sy = 1.0f;
    sysAlertSprite.list = sysAlertTexlist;
    sysAlertSprite.animation = &sysAlertSpriteAnims[index];
    sysAlertSprite.angle = 0;
    njDrawSprite2D(&sysAlertSprite, 0, 1, -1500.0f);
}
