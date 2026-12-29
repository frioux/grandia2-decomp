/* The battle's sounds (src/battle/btl_sound.c). The driver's handles are shared
 * out: effects take 0 to 0x3F in turn, held effects 0x40 to 0x5F. */
#ifndef BTL_SOUND_H
#define BTL_SOUND_H

#include "common.h"
#include "ninja.h"
#include "sd_client.h"

#define SOUND_HANDLES 0x80
#define SOUND_HANDLE_HELD 0x40
#define SOUND_HANDLE_HELD_END 0x60
#define SOUND_HANDLE_STREAM_B 0x7D  /* voices */
#define SOUND_HANDLE_STREAM_A 0x7E  /* music */
#define SOUND_HANDLE_TEST 0x7F

extern void SoundLoadBanks(void);
extern void SoundLoadPackBank(void *pack);
extern void SoundShutdownPrepare(void);
extern void SoundStopAll(void);
extern s32 SePlay(s32 sound, NJS_VECTOR *position);
extern s32 SePlayHeld(s32 sound, NJS_VECTOR *position);
extern s32 SePlayEx(s32 sound, s32 arg1, s32 arg2, s32 arg3);
extern s32 BankLoadAsync(s32 bank, void *data);
extern void MusicPlayStream(s32 sound);
extern void VoicePlayStream(s32 sound);
extern void VoicePlayStored(void);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void SoundUpdate(void);
extern void SoundListenerFromCamera(void);

#endif
