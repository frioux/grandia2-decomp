/* The battle's sounds: loading the banks, playing effects, music and voices,
 * and the debug menu's page that plays them by number. */
#include "common.h"
#include "slots.h"
#include "btl_actor.h"
#include "btl_camera.h"
#include "btl_dbg.h"
#include "btl_files.h"
#include "btl_sound.h"
#include "btl_unit.h"

/* what SoundTest keeps in btlDebugColumn */
typedef struct {
    s32 digit;              /* being changed */
    s32 sound;
    s32 stream;
} SoundPick;

#define PICK (*(SoundPick *)btlDebugColumn)

#define FRAME_SOUNDS 16

extern char *btlCharacterBankFiles[];
extern s32 btlCharacterBanks[];
extern char btlCommonBankFile[];
extern s32 btlCommonBank;
extern s32 btlExitBank;         /* the file of the bank that is loaded on leaving */
extern s32 btlSeHandle;
extern s32 btlHeldSeHandle;
extern s32 btlFrameSeCount;     /* what has been played this frame: each sound once */
extern s32 btlFrameSeList[];
extern s32 btlBankLoadState;
extern s32 btlMusicStream;
extern s32 btlVoiceStream;
extern void BtlFileReadBeginStub(void);

/* The debug menu, the memory pool, unpacking, this file and the first pages of
 * the debug menu seem to have been one file (docs/battle.md). */
NUMBER_STRINGS(STRINGS_10("a") STRINGS_5("b") STRINGS_2("c") STRINGS_1("d"))

void SoundLoadBanks(void) {
    SdBankRequest request;
    SdVolumeRequest channel;
    s32 i;
    s32 j;
    s32 bank;

    btlExitBank = 0;
    if (btlStartMode == 0) {
        gdFsChangeDir(STR_00166518);
        for (i = 0; i < 4; i++) {
            if (btlParty[i].character != 0) {
                if (btlRageDisabled != 0 && btlParty[i].character == 3) {
                    if (BtlFileLoad(btlCharacterBankFiles[7], btlWorkBuffer) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[7];
                } else {
                    if (BtlFileLoad(btlCharacterBankFiles[btlParty[i].character - 1], btlWorkBuffer) == 0) {
                        return;
                    }
                    bank = btlCharacterBanks[btlParty[i].character - 1];
                }
                request.bank = bank;
                request.unk0 = 0;
                request.data = btlWorkBuffer;
                request.unkC = 0;
                sdLoadBank(&request);
                sdFlush();
            }
        }
        gdFsChangeDir(STR_00166520);
        if (BtlFileLoad(btlCommonBankFile, btlWorkBuffer) == 0) {
            return;
        }
        request.unk0 = 0;
        request.bank = btlCommonBank;
        request.data = btlWorkBuffer;
        request.unkC = 0;
        sdLoadBank(&request);
        sdFlush();
        gdFsChangeDir(STR_00166530);
    }
    btlSeHandle = 0;
    btlHeldSeHandle = SOUND_HANDLE_HELD;
    btlFrameSeCount = 0;
    btlBankLoadState = 0;
    btlVoiceStream = 0;
    sdSetDistanceScale(10.0f);
    channel.volume = 0xFF;
    channel.time = 0;
    for (j = 0; j < SOUND_HANDLES; j++) {
        channel.handle = j;
        sdSetVolume(&channel);
    }
}

/* Loads the bank in the entry 10 of a pack. */
void SoundLoadPackBank(void *pack) {
    SdBankRequest request;

    request.unk0 = 0;
    request.bank = 700;
    request.data = PackEntry(pack, 10);
    request.unkC = 0;
    sdLoadBank(&request);
}

void SoundShutdownPrepare(void) {
    if (btlExitBank == 0) {
        BtlFileReadBeginStub();
        if (btlAbortStatus >= 0) {
            gdFsChangeDir(STR_00166518);
            btlExitBank = BtlFileLoad(STR_00166538, 0);
        }
    }
}

/* Stops every sound and loads the bank of the program that comes next. */
void SoundStopAll(void) {
    SdBankRequest request;
    s32 i;

    for (i = 0; i < SOUND_HANDLES; i++) {
        sdStop(i);
    }
    njWaitVSync();
    if (btlExitBank != 0) {
        request.unk0 = 0;
        request.bank = 0x1D;
        request.data = (void *)btlExitBank;
        request.unkC = 0;
        sdLoadBank(&request);
        sdFlush();
    }
}

/* Plays an effect, at a place if one is given. */
s32 SePlay(s32 sound, NJS_VECTOR *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;

    if (btlFrameSeCount >= FRAME_SOUNDS) {
        return -1;
    }
    for (i = 0; i < btlFrameSeCount; i++) {
        if (btlFrameSeList[i] == sound) {
            return -1;
        }
    }
    btlFrameSeList[btlFrameSeCount] = sound;
    btlFrameSeCount++;
    btlSeHandle++;
    if (btlSeHandle >= SOUND_HANDLE_HELD) {
        btlSeHandle = 0;
    }
    if (position == NULL) {
        request.sound = sound;
        request.handle = btlSeHandle;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        if (sdPlay(&request) != 0) {
            sdStop(btlSeHandle);
        }
    } else {
        at.sound = sound;
        at.handle = btlSeHandle;
        at.position[0] = position->x;
        at.position[1] = position->y;
        at.position[2] = position->z;
        if (sdPlayAt(&at) != 0) {
            sdStop(btlSeHandle);
        }
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = btlSeHandle;
    sdSetVolume(&volume);
    return btlSeHandle;
}

/* The same for an effect that goes on until it is stopped. */
s32 SePlayHeld(s32 sound, NJS_VECTOR *position) {
    SdPlayRequest request;
    SdPlayAtRequest at;
    SdVolumeRequest volume;
    s32 i;

    if (btlFrameSeCount >= FRAME_SOUNDS) {
        return -1;
    }
    for (i = 0; i < btlFrameSeCount; i++) {
        if (btlFrameSeList[i] == sound) {
            return -1;
        }
    }
    btlFrameSeList[btlFrameSeCount] = sound;
    btlFrameSeCount++;
    btlHeldSeHandle++;
    if (btlHeldSeHandle >= SOUND_HANDLE_HELD_END) {
        btlHeldSeHandle = SOUND_HANDLE_HELD;
    }
    if (position == NULL) {
        request.sound = sound;
        request.handle = btlHeldSeHandle;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        if (sdPlay(&request) != 0) {
            sdStop(btlHeldSeHandle);
        }
    } else {
        at.sound = sound;
        at.handle = btlHeldSeHandle;
        at.position[0] = position->x;
        at.position[1] = position->y;
        at.position[2] = position->z;
        if (sdPlayAt(&at) != 0) {
            sdStop(btlHeldSeHandle);
        }
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = btlHeldSeHandle;
    sdSetVolume(&volume);
    return btlHeldSeHandle;
}

/* SePlayHeld with the other words of the request. */
s32 SePlayEx(s32 sound, s32 arg1, s32 arg2, s32 arg3) {
    SdPlayRequest request;
    SdVolumeRequest volume;
    s32 i;

    if (btlFrameSeCount >= FRAME_SOUNDS) {
        return -1;
    }
    for (i = 0; i < btlFrameSeCount; i++) {
        if (btlFrameSeList[i] == sound) {
            return -1;
        }
    }
    btlFrameSeList[btlFrameSeCount] = sound;
    btlFrameSeCount++;
    btlHeldSeHandle++;
    if (btlHeldSeHandle >= SOUND_HANDLE_HELD_END) {
        btlHeldSeHandle = SOUND_HANDLE_HELD;
    }
    request.sound = sound;
    request.handle = btlHeldSeHandle;
    request.unk8 = arg1;
    request.unkC = arg2;
    request.unk10 = arg3;
    if (sdPlay(&request) != 0) {
        sdStop(btlHeldSeHandle);
    }
    volume.volume = 0xFF;
    volume.time = 0;
    volume.handle = btlHeldSeHandle;
    sdSetVolume(&volume);
    return btlHeldSeHandle;
}

/* Loads a bank from memory in steps, one a call; 1 when it is loaded. */
s32 BankLoadAsync(s32 bank, void *data) {
    SdBankRequest request;
    s32 handle;

    if (btlBankLoadState == 0) {
        for (handle = SOUND_HANDLE_HELD; handle < SOUND_HANDLE_HELD_END; handle++) {
            sdStop(handle);
        }
        btlHeldSeHandle = SOUND_HANDLE_HELD;
        btlBankLoadState = bank;
        return 0;
    } else if (btlBankLoadState == -1) {
        if (mSdLoading() == 0) {
            btlBankLoadState = 0;
            return 1;
        }
    } else {
        request.unk0 = 0;
        request.bank = bank;
        request.data = data;
        request.unkC = 0;
        sdLoadBank(&request);
        btlBankLoadState = -1;
    }
    return 0;
}

void MusicPlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(SdStreamRequest *);

    sdStop(SOUND_HANDLE_STREAM_A);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_A;
    btlMusicStream = sound;
    play = mSdPlayStream; /* matching quirk: read here, not in the call */
    request.lsn = 0;
    request.sectors = 0;
    play(&request);
    volume.handle = SOUND_HANDLE_STREAM_A;
    volume.volume = 0xFF;
    volume.time = 0;
    sdSetVolume(&volume);
}

void VoicePlayStream(s32 sound) {
    SdStreamRequest request;
    SdVolumeRequest volume;
    s32 (*play)(SdStreamRequest *);

    sdStop(SOUND_HANDLE_STREAM_B);
    request.sound = sound;
    request.handle = SOUND_HANDLE_STREAM_B;
    btlVoiceStream = sound;
    play = mSdPlayStream; /* matching quirk: read here, not in the call */
    request.lsn = 0;
    request.sectors = 0;
    play(&request);
    volume.handle = SOUND_HANDLE_STREAM_B;
    volume.volume = 0xFF;
    volume.time = 0;
    sdSetVolume(&volume);
}

/* Starts the voice that VoicePlayStream made ready. */
void VoicePlayStored(void) {
    SdPlayRequest request;

    if (btlVoiceStream != 0) {
        request.handle = SOUND_HANDLE_STREAM_B;
        request.sound = btlVoiceStream;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        sdPlay(&request);
        btlVoiceStream = 0;
    }
}

void SoundSetVolume(s32 handle, s32 volume, s32 time) {
    SdVolumeRequest request;

    request.handle = handle;
    request.volume = volume;
    request.time = time;
    sdSetVolume(&request);
}

/* Each frame: starts the music when it is ready. */
void SoundUpdate(void) {
    s8 status[8];
    SdPlayRequest request;

    btlFrameSeCount = 0;
    mSdGetStatus(SOUND_HANDLE_STREAM_A, status);
    if (status[0] == 2) {
        request.handle = SOUND_HANDLE_STREAM_A;
        request.sound = btlMusicStream;
        request.unk8 = 0;
        request.unkC = 0;
        request.unk10 = 0;
        sdPlay(&request);
    }
}

/* Puts the listener where the camera is, facing what it looks at. */
void SoundListenerFromCamera(void) {
    NJS_VECTOR eye;
    f32 facing[4];
    NJS_VECTOR direction;

    direction.x = btlCameraShot.eye.x - btlCameraShot.target.x;
    direction.y = btlCameraShot.eye.y - btlCameraShot.target.y;
    direction.z = btlCameraShot.eye.z - btlCameraShot.target.z;
    eye.x = btlCameraShot.eye.x;
    eye.y = btlCameraShot.eye.y;
    eye.z = btlCameraShot.eye.z;
    njUnitVector(&direction);
    facing[0] = direction.x;
    facing[1] = direction.y;
    facing[2] = direction.z;
    facing[3] = 0.0f;
    sdSetListener(&eye.x, facing);
}

/* The debug menu's page that plays a sound or a stream by its number. The low
 * byte of the cursor is the line; 0x100 is added while the number is changed,
 * a digit at a time. */
void SoundTest(void) {
    union {
        SdPlayRequest request;
        SdStatus status;
    } sd;

    s32 number;
    s32 weight;
    s32 i;
    s32 line;

    if (btlDebugCursor >= 0x100) {
        number = !(btlDebugCursor & 0xFF) ? PICK.sound : PICK.stream;
        if (btlPads[1].pressed & PAD_UP) {
            weight = 1;
            for (i = PICK.digit; i > 0; i--) {
                weight *= 10;
            }
            number += weight;
            while (number >= 10000) {
                number -= 10000;
            }
        } else if (btlPads[1].pressed & PAD_DOWN) {
            weight = 1;
            for (i = PICK.digit; i > 0; i--) {
                weight *= 10;
            }
            number -= weight;
            while (number < 0) {
                number += 10000;
            }
        } else if (btlPads[1].pressed & PAD_LEFT) {
            if (++PICK.digit >= 4) {
                btlDebugCursor -= 0x100;
            }
        } else if (btlPads[1].pressed & PAD_RIGHT) {
            if (--PICK.digit < 0) {
                PICK.digit = 0;
            }
        }
        if (!*(u8 *)&btlDebugCursor) {
            PICK.sound = number;
        } else {
            PICK.stream = number;
        }
    } else {
        DBG_MOVE_CURSOR(4) else if (btlPads[1].pressed & PAD_RIGHT) {
            if (btlDebugCursor == 0 || btlDebugCursor == 2) {
                btlDebugCursor += 0x100;
                PICK.digit = 3;
            }
        }
    }
    if (btlPads[1].pressed & PAD_A) {
        switch (*(u8 *)&btlDebugCursor) {
        case 0:
            sdStop(SOUND_HANDLE_TEST);
            sd.request.handle = SOUND_HANDLE_TEST;
            sd.request.sound = PICK.sound;
            sd.request.unk8 = 0;
            sd.request.unkC = 0;
            sd.request.unk10 = 0;
            if (!sdPlay(&sd.request)) {
                break;
            }
        case 1:
            sdStop(SOUND_HANDLE_TEST);
            break;
        case 2:
            MusicPlayStream(PICK.stream);
            break;
        case 3:
            sdStop(SOUND_HANDLE_STREAM_A);
            break;
        }
    }
    njPrint(AT(1, 7), STR_00166540);
    line = (u8)btlDebugCursor;
    if (line < 2) {
        DbgBtlPrintCursor(1, line + 9);
    } else {
        DbgBtlPrintCursor(1, line + 14);
    }
    if (btlDebugCursor == 0x100) {
        njPrint(AT(16 - PICK.digit, 10), STR_00166550);
    } else if (btlDebugCursor == 0x102) {
        njPrint(AT(16 - PICK.digit, 17), STR_00166550);
    }
    njPrint(AT(3, 9), STR_00166558, PICK.sound);
    njPrint(AT(3, 10), STR_00166568);
    njPrint(AT(3, 16), STR_00166578, PICK.stream);
    njPrint(AT(3, 17), STR_00166568);
    mSdGetStatus(SOUND_HANDLE_TEST, &sd.status);
    njPrint(AT(24, 9), STR_00166588, sd.status.volume);
    njPrint(AT(24, 10), STR_00166598, sd.status.userVolume);
    njPrint(AT(24, 11), STR_001665A8, sd.status.state);
    njPrint(AT(24, 12), STR_001665B8, sd.status.type);
    njPrint(AT(24, 13), STR_001665C8, (s8)sd.status.attr);
    njPrint(AT(24, 14), STR_001665D8, (s8)sd.status.result);
    mSdGetStatus(SOUND_HANDLE_STREAM_A, &sd.status);
    njPrint(AT(24, 16), STR_00166588, sd.status.volume);
    njPrint(AT(24, 17), STR_00166598, sd.status.userVolume);
    njPrint(AT(24, 18), STR_001665A8, sd.status.state);
    njPrint(AT(24, 19), STR_001665B8, sd.status.type);
    njPrint(AT(24, 20), STR_001665C8, (s8)sd.status.attr);
    njPrint(AT(24, 21), STR_001665D8, (s8)sd.status.result);
}
