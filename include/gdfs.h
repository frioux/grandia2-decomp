/* The disc file functions of the main executable, as the overlays use them. */
#ifndef GDFS_H
#define GDFS_H

#include "common.h"
#include "slots.h"

/* what gdFsOpen returns, as far as the overlays look into it */
typedef struct {
    s32 unk0;
    s32 lsn; /* where the file starts on the disc */
} GdFsFile;

#define gdFsGetFileSizeFile (*(void (**)(GdFsFile *, s32 *))gdFsGetFileSizeSlot)
#define gdFsGetFileSctSizeFile (*(void (**)(GdFsFile *, s32 *))gdFsGetFileSctSizeSlot)
#define gdFsReqDrvReadFile (*(s32 (**)(GdFsFile *, s32))gdFsReqDrvReadSlot)
#define gdFsCloseFile (*(void (**)(GdFsFile *))gdFsCloseSlot)

#endif
