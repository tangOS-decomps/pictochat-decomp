#ifndef NITRO_FS_FS_H
#define NITRO_FS_FS_H

// NitroSDK fs/fs: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/fs_command.h"

#ifdef __cplusplus
extern "C" {
#endif

void FSi_ExecuteAsyncCommand(FSFile *file);
void FSi_ExecuteSyncCommand(FSFile *file);
FSFile * FSi_NextCommand(FSArchive *arc, BOOL owner);
BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking);
s32 FS_ReadFile(FSFile *file, void *buffer, s32 length);
BOOL FS_SeekFile(FSFile *file, s32 offset, int from);

#ifdef __cplusplus
}
#endif

#endif // NITRO_FS_FS_H
