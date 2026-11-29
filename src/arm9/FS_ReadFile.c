// decomp: module=unk_autoload_0 addr=0x02338a54 name=FS_ReadFile
// Returns the number of bytes read, or -1 when the arguments were rejected.

#include "include/fs_command.h"

#pragma thumb on

#define FS_RESULT_INVALID_PARAMETER 6

BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking);

int FS_ReadFile(FSFile *file, void *buffer, int length)
{
    FSArgumentForReadFile arg[1];

    file->argument = arg;
    arg->buffer = buffer;
    arg->length = (u32)length;

    if (FSi_SendCommand(file, FS_COMMAND_READFILE, TRUE)) {
        length = (int)arg->length;
    } else if (file->error == FS_RESULT_INVALID_PARAMETER) {
        length = -1;
    } else {
        length = (int)arg->length;
    }
    return length;
}
