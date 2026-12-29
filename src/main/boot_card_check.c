/*
 * The memory card check at boot: whether either port has a card with room for
 * a save, and the alert picture shown until the player goes on or puts one in.
 */
#include "mc.h"
#include "ninja_api.h"
#include "pd_pad.h"
#include "system.h"

/* what sysCheckCardSpace says of a port; the pictures of the alert are in the
 * same order */
#define BOOT_CARD_NONE 0
#define BOOT_CARD_PORT1 1 /* there is room */
#define BOOT_CARD_PORT2 2
#define BOOT_CARD_BOTH 3
#define BOOT_CARD_FULL 8

extern s32 sysCardSlotState[2]; /* BOOT_CARD_* of each port */
extern s32 sysCardSlotStateChanged;
extern void *sysAlertTextureBuffer;
extern u8 sysAlertTexMemList[];
extern NJS_TEXNAME sysAlertTexNames[];
extern NJS_TEXLIST sysAlertTexlist;
extern NJS_TEXANIM sysAlertSpriteAnims[];
extern NJS_SPRITE sysAlertSprite;

extern u32 syCblCheckBroadcast(void);

void initAlert(void);
void exitAlert(void);
void sysAlertChangedStub(s32 result);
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
    printf(STR_003FA8F8, info.roomClusters >> 1);
    if (info.roomClusters >> 1 > 0x40 || mcFindFile(port, STR_003FA908) == 0) {
        return BOOT_CARD_FULL;
    }
    return port == 0 ? BOOT_CARD_PORT1 : BOOT_CARD_PORT2;
}

/* A card went in (event 1) or out (2). */
s32 sysCardEventCallback(s32 port, s32 event, s32 result) {
    if (event == 1) {
        if (result == CARD_ERR_DISCONNECTED) {
            sysCardSlotState[port] = BOOT_CARD_FULL;
        } else {
            sysCardSlotState[port] = sysCheckCardSpace(port);
        }
        sysCardSlotStateChanged = 1;
    }
    if (event == 2) {
        sysCardSlotStateChanged = 1;
        sysCardSlotState[port] = BOOT_CARD_NONE;
    }
    return 0;
}

/* The two ports' states taken together. */
s32 sysCardCheckResult(void) {
    if (sysCardSlotState[0] != BOOT_CARD_FULL && sysCardSlotState[1] != BOOT_CARD_FULL) {
        if (sysCardSlotState[0] == BOOT_CARD_NONE && sysCardSlotState[1] == BOOT_CARD_NONE) {
            return BOOT_CARD_NONE;
        }
        /* matching quirk: structured returns become conditional moves */
        if (sysCardSlotState[0] == BOOT_CARD_PORT1) {
            if (sysCardSlotState[1] == BOOT_CARD_PORT2) {
                return BOOT_CARD_BOTH;
            }
            goto one;
        }
        if (sysCardSlotState[1] == BOOT_CARD_PORT2) {
            return BOOT_CARD_PORT2;
        }
        goto full;
    one:
        return BOOT_CARD_PORT1;
    }
full:
    return BOOT_CARD_FULL;
}

/* The boot's check: shows the alert until A or start is pressed or a card
 * with room is there. */
void checkSaveArea(void) {
    s32 result;
    PDS_PERIPHERAL *pad;

    printf(STR_003FA920);
    mcSetCompleteCallback(sysCardEventCallback);
    mcInit(0, 0, 0, 0);
    if (sysCardCheckResult() != BOOT_CARD_FULL) {
        initAlert();
        njSetBackColor(0, 0, 0);
        result = sysCardCheckResult();
        sysAlertChangedStub(result);
        while (1) {
            mcStat(0);
            pad = padGetPeripheral(0);
            if (sysCardSlotStateChanged != 0) {
                result = sysCardCheckResult();
                if (result == BOOT_CARD_FULL) {
                    break;
                }
                sysAlertChangedStub(result);
                printf(STR_003FA938, sysCardSlotState[0], sysCardSlotState[1]);
                sysCardSlotStateChanged = 0;
            }
            drawAlert(result);
            if (pad->press & PDD_DGT_TA) {
                break;
            }
            if (pad->press & PDD_DGT_ST) {
                break;
            }
            njWaitVSync();
        }
        exitAlert();
    }
    mcSetCompleteCallback(0);
    mcCheckSync();
}

/* Loads the four alert pictures, with the aspect set for the broadcast
 * standard. */
void initAlert(void) {
    f32 aspect;

    printf(STR_003FA940);
    switch (syCblCheckBroadcast()) {
    case 1:
        aspect = 1.0f;
        break;
    case 0:
        aspect = 0.91f;
        break;
    case 2:
        aspect = 1.09f;
        break;
    }
    njSetAspect(1.0f, aspect);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    gdFsChangeDir(STR_003FA950);
    njInitTexture(sysAlertTexMemList, 0x80);
    sysAlertTextureBuffer = memAlloc(0x200080);
    njInitTextureBuffer(sysAlertTextureBuffer, 0x200080);
    njSetTextureName(&sysAlertTexNames[0], STR_003FA958, 0, 0x800000);
    njSetTextureName(&sysAlertTexNames[1], STR_003FA968, 1, 0x800000);
    njSetTextureName(&sysAlertTexNames[2], STR_003FA978, 2, 0x800000);
    njSetTextureName(&sysAlertTexNames[3], STR_003FA988, 3, 0x800000);
    if (njLoadTexture(&sysAlertTexlist) == -1) {
        memFree(sysAlertTextureBuffer);
        njExitTexture();
    } else {
        memFree(sysAlertTextureBuffer);
        njSetTexture(&sysAlertTexlist);
    }
}

void exitAlert(void) {
    njExitTexture();
}

/* does nothing */
void sysAlertChangedStub(s32 result) {
}

/* index: the BOOT_CARD_* whose picture is shown */
void drawAlert(s32 index) {
    sysAlertSprite.p.x = 64.0f;
    sysAlertSprite.p.y = 24.0f;
    sysAlertSprite.sx = 1.0f;
    sysAlertSprite.sy = 1.0f;
    sysAlertSprite.tlist = &sysAlertTexlist;
    sysAlertSprite.tanim = &sysAlertSpriteAnims[index];
    sysAlertSprite.ang = 0;
    njDrawSprite2D(&sysAlertSprite, 0, -1500.0f, 1);
}
