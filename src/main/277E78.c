#include "common.h"

extern u8 movReadBuf[], movVoBuf[], movVideoDec[], movAudioDec[];
extern s32 movDecThreadId, movDefThreadId;
extern void readBufDelete(void *), voBufDelete(void *), videoDecDelete(void *), audioDecDelete(void *);
extern void TerminateThread(s32), DeleteThread(s32);
/* G: 8 */

void movTerm(void) {
    readBufDelete(movReadBuf);
    voBufDelete(movVoBuf);
    TerminateThread(movDecThreadId);
    DeleteThread(movDecThreadId);
    TerminateThread(movDefThreadId);
    DeleteThread(movDefThreadId);
    videoDecDelete(movVideoDec);
    audioDecDelete(movAudioDec);
}
