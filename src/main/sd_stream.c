/* The sound driver: its tick, its handles and volumes. */
/* G: 8 */
#include "common.h"
#include "sd.h"

/* GR2.IDX */
/* The IOP's state as copied to the EE, 8 bytes per stream channel or bank. */
typedef struct {
    u8 state;
    u8 unk1[0x3];
    s32 duration;
} SdIopEntry;

typedef struct {
    u8 unk0[0x40];
    SdIopEntry entry[1];
} SdIopStatus;

typedef struct {
    s16 open;
    u8 unk2[0xE];
} SdStreamChannel;

extern s32 sndBankLoadStep;
extern void iopUpdate();
extern void iopBusyWait();
extern void sdPumpBankLoad();
extern SdStreamChannel sndStrmSlots[];
extern s32 sndFadeInStep[];
/* fade step by rate */
extern s32 sndFadeOutRate[];
/* fade factor by rate */
extern s32 sndSeVoiceTimer[24];
extern s8 sndSeVoiceState[24];
extern SdHandle sdHandles[64];
extern SdIopStatus *sndIopStatus;
extern s8 sndPaused;
/* paused */
extern s32 sndInitDone;
/* driver running */
extern s32 iopCommand(s32, s32, s32, s32);
extern s32 sndLastVblank;
extern s32 vblankCount(void);
extern u8 sndPcmBuf[0x8000];
extern s8 sndPcmMonitorOff;
extern s8 sndMovieStreaming;
extern s8 sndFindHandleLock;
extern s32 sndSeVoiceVol[24];
extern s8 sndHandleStopLock;
/* STZ.IDX as loaded at 0x3F5F80: a start sector (low 20 bits) and a key. */
extern u32 sdStzIndex[1024];
extern s32 sndVolumeCurve[256];
/* volume curve, of 10000 */
extern s32 sndPanTable[];
extern f32 D_00401708;
extern f32 D_0040170C;
extern f32 D_00401710;
extern f32 atanf(f32);

s32 sdRelease(SdHandle *h);
s32 sdSendVolume(SdHandle *h, s32 gain);
void sdPanVolume(s32 base, s32 gain, s32 volume, s32 pan, s32 *left, s32 *right);

s32 sdLoading(void) {
    return sndBankLoadStep;
}

void sdFlush(void) {
    if (sndBankLoadStep != 0) {
        do {
            iopUpdate();
            sdPumpBankLoad();
            iopBusyWait();
        } while (sndBankLoadStep != 0);
    }
}

/* The driver's tick, once a vertical blank. */
void sdTick(void) {
    SdHandle *h;
    u8 state;
    s32 gain;
    s32 i;

    h = sdHandles;
    if (sndInitDone == 0) {
        return;
    }
    sdPumpBankLoad();
    if (sndPaused != 0) {
        return;
    }
    for (i = 0; i < 64; i++, h++) {
        if (h->state == 3) {
            h->position++;
            if (h->duration > 0 && h->position >= h->duration) {
                sdRelease(h);
            }
        }
        if (h->type == 4 && h->state > 0) {
            switch (h->state) {
            case 1:
                if ((u32)(sndIopStatus->entry[h->bank].state - 3) < 3) {
                    h->state = 2;
                }
                break;
            case 2:
                if (h->voice == 0) {
                    h->voice = 1;
                    h->duration = sndIopStatus->entry[h->bank].duration;
                }
                if (h->sample != 0) {
                    if (iopCommand(0x218, h->bank, 0, 0) != 0) {
                        h->sample = 2;
                        h->state = 3;
                    }
                }
                break;
            default:
                if ((s8)sndIopStatus->entry[h->bank].state == 0xB) {
                    h->state = -1;
                    sndStrmSlots[h->bank + 2].open = 0;
                }
                break;
            }
        }
        if (h->state != 0) {
            gain = h->gain;
            if (gain < h->target) {
                gain += sndFadeInStep[h->fadeIndex];
                gain += sndFadeInStep[h->fadeIndex];
                if (gain > h->target) {
                    gain = h->target;
                }
                if (sdSendVolume(h, gain) != 0) {
                    h->gain = gain;
                }
            }
            if (h->gain > h->target) {
                gain = gain * sndFadeOutRate[h->fadeIndex] / 10000 * sndFadeOutRate[h->fadeIndex] / 10000;
                if (gain < h->target) {
                    gain = h->target;
                }
                if (sdSendVolume(h, gain) != 0) {
                    h->gain = gain;
                }
            }
        }
    }
    for (i = 0; i < 24; i++) {
        s32 *hold = sndSeVoiceState + i;
        s32 *timer = sndSeVoiceTimer + i;
        if (sndSeVoiceState[i] < 0) {
            sndSeVoiceState[i]++;
        }
        if (*timer > 0) {
            (*timer)--;
            if (sndSeVoiceState[i] > 0 && *timer == 0) {
                if (iopCommand(0x220, i, 0, 0) != 0) {
                    sndSeVoiceState[i] = -10;
                } else {
                    *timer = 1;
                }
            }
        }
    }
}

/* Runs the driver's tick once for every vertical blank since the last call. */
void sdUpdate(void) {
    s32 now;
    s32 i;
    s32 n;

    now = vblankCount();
    n = now - sndLastVblank;
    if (n > 0) {
        i = n;
        do {
            i--;
            sdTick();
        } while (i != 0);
    }
    sndLastVblank = now;
}

void sdUnused2(void) {
}

void sdUnused3(void) {
}

void sdUnused4(void) {
}

void SndPcmMonitorOff(void) {
    s32 i;
    u64 *p;

    p = (u64 *)sndPcmBuf;
    for (i = 0; i < 0x8000; i += 8) {
        *p++ = 0;
    }
    iopCommand(0x2C0, 0, 0, 0);
    sndPcmMonitorOff = 1;
}

void SndPcmMonitorOn(void) {
    s32 i;
    u64 *p;

    sndPcmMonitorOff = 0;
    iopCommand(0x2C0, 1, 0, 0);
    p = (u64 *)sndPcmBuf;
    for (i = 0; i < 0x8000; i += 8) {
        *p++ = 0;
    }
    sndMovieStreaming = 0;
}

SdHandle *sdFindHandle(s32 handle) {
    SdHandle *h;
    SdHandle *unused;
    s32 i;

    if (sndFindHandleLock != 0) {
        return NULL;
    }
    sndFindHandleLock = 1;
    h = sdHandles;
    unused = NULL;
    for (i = 0; i < 64; i++, h++) {
        if (handle == h->handle) {
            if (h->state != 0) {
                sndFindHandleLock = 0;
                return h;
            }
        } else if (h->state != 0) {
            continue;
        }
        if (unused == NULL) {
            unused = h;
        }
    }
    for (i = 0, h = sdHandles; i < 64; i++, h++) {
        if (handle == h->handle) {
            sndFindHandleLock = 0;
            return h;
        }
    }
    sndFindHandleLock = 0;
    return unused;
}

/* The handle of the stream on a channel, or -1. */
s32 sdFindStream(s32 channel) {
    SdHandle *h;
    s32 i;

    h = sdHandles;
    for (i = 0; i < 64; i++, h++) {
        if (h->state > 0 && h->type == 4 && h->bank == channel) {
            return h->handle;
        }
    }
    return -1;
}

/* Stops both stream channels. */
void sdStopStreams(void) {
    s32 i;
    s32 handle;

    for (i = 0; i < 2; i++) {
        if (sndStrmSlots[i + 2].open != 0) {
            handle = sdFindStream(i);
            if (handle < 0) {
                iopCommand(0x228, i, 0, 0);
            } else {
                sdRelease(sdFindHandle(handle));
            }
        }
    }
}

/* voice state: 0 free, 1 keyed on, negative: cooling */
/* Picks a voice for a sample, stealing the quietest one if none is free. */
s32 sdAllocVoice(void) {
    s32 i;
    SdHandle *h;
    SdHandle *found;
    s32 quietest;
    s32 voice;
    s32 best;

    for (i = 0; i < 24; i++) {
        if (sndSeVoiceState[i] == 0) {
            return i;
        }
    }
    found = NULL;
    quietest = 0x7FFF;
    best = -1;
    h = sdHandles;
    for (i = 0; i < 64; i++, h++) {
        if (h->state != 0 && h->type == 5) {
            voice = h->voice;
            if (sndSeVoiceVol[voice] < quietest) {
                quietest = sndSeVoiceVol[voice];
                best = voice;
                found = h;
            }
        }
    }
    if (best >= 0) {
        found->state = 0;
        sndSeVoiceTimer[best] = 1;
        found->voice = -1;
        sndSeVoiceState[best] = 0;
        return best;
    }
    for (i = 0; i < 24; i++) {
        if (sndSeVoiceState[i] < 0) {
            sndSeVoiceState[i] = 0;
            return i;
        }
    }
    return best;
}

s32 sdRelease(SdHandle *h) {
    if (sndHandleStopLock != 0) {
        return -0xB;
    }
    sndHandleStopLock = 1;
    if (h->state > 0) {
        switch (h->type) {
        case 5:
            if (h->voice != -1) {
                if (h->state == 3) {
                    sndSeVoiceTimer[h->voice] = 1;
                } else {
                    sndSeVoiceState[h->voice] = 0;
                }
                h->voice = -1;
            }
            h->state = 0;
            break;
        case 4:
            if (iopCommand(0x228, h->bank, 0, 0) == 0) {
                sndHandleStopLock = 0;
                return -0xB;
            }
            sndStrmSlots[h->bank + 2].open = 0;
            h->state = 0;
            break;
        case 10:
            break;
        default:
            h->state = 0;
            sndHandleStopLock = 0;
            return -4;
        }
        h->fadeIndex = 0;
        h->gain = 0;
        h->target = 0;
    }
    sndHandleStopLock = 0;
    return 0;
}

s32 sdFindStz(s32 channel, s32 key, s32 *sectors) {
    u32 *p;
    u32 entry;
    s32 i;

    key <<= 20;
    p = sdStzIndex;
    for (i = 0; i < 1024; i++) {
        entry = *p++;
        if ((entry & 0x7FF00000) == key) {
            *sectors = (*p & 0xFFFFF) - (entry & 0xFFFFF);
            return entry;
        }
    }
    return -4;
}

/* Sends a handle's volume with the given fade gain to the IOP. */
s32 sdSendVolume(SdHandle *h, s32 gain) {
    s32 result;
    s32 base;
    SdSound *sound;
    s32 left, right;

    result = -4;
    switch (h->type) {
    case 5:
        sound = &sdSoundTable[h->sound];
        base = sound->u.s.volume;
        result = base & 0x7FFF;
        sdPanVolume(result, gain, h->volume, h->pan, &left, &right);
        if (h->voice != -1) {
            result = iopCommand(0x230, h->voice, left, right);
        }
        break;
    case 4:
        result = iopCommand(0x234, h->bank, gain, 0);
        break;
    case 10:
        break;
    }
    return result;
}

/* pan curve, of 10000 */
/* Left and right volumes from a base volume, fade gain, 0..255 volume and pan. */
void sdPanVolume(s32 base, s32 gain, s32 volume, s32 pan, s32 *left, s32 *right) {
    s32 level;

    level = base * gain / 10000;
    level = level * sndVolumeCurve[volume] / 10000;
    pan >>= 2;
    *left = level * sndPanTable[pan * 2] / 10000;
    *right = level * sndPanTable[pan * 2 + 1] / 10000;
}

s8 *SndIniReadLine(s8 *dst, s8 *src) {
    s32 keep = 1;

    while (*src != '\n') {
        s8 c = *src;

        if (c <= ' ') {
            c = 0;
        }
        src++;
        if (c == ';') {
            c = 0;
            keep = 0;
        }
        if (c != 0 && keep != 0) {
            *dst++ = c;
        }
    }
    *dst = 0;
    return src + 1;
}

/* Direction of (x, z) in 1/256 turns. */
u8 sdAngle(f32 x, f32 z) {
    f32 angle;

    if (z == 0.0f) {
        z = D_00401708;
    }
    angle = atanf(-x / z);
    if (z < 0.0f) {
        angle += D_0040170C;
    }
    return (s32)(angle * 128.0f / D_00401710);
}
