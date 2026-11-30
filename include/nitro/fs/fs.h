#ifndef NITRO_FS_FS_H
#define NITRO_FS_FS_H

// NitroSDK fs: the file system over the ROM's FAT/FNT and the FSFile handle.

#include "include/nds/types.h"
#include "include/fs_command.h"

#ifdef __cplusplus
extern "C" {
#endif

void FSi_ExecuteAsyncCommand(FSFile *file);
void FSi_ExecuteSyncCommand(FSFile *file);
FSFile *FSi_NextCommand(FSArchive *arc, BOOL owner);
BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking);
s32 FS_ReadFile(FSFile *file, void *buffer, s32 length);
BOOL FS_SeekFile(FSFile *file, s32 offset, int from);

FSResult FSi_WaitForArchiveCompletion(FSFile *file, FSResult result);
void FSi_ReleaseCommand(FSFile *file, FSResult result);
BOOL FSi_IsEventCommand(FSCommandType command);
FSResult FSi_TranslateCommand(FSFile *file, FSCommandType command);
void FS_InitFile(FSFile *file);

#ifdef __cplusplus
}
#endif

#endif // NITRO_FS_FS_H
