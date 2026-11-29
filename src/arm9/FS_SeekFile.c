// decomp: module=unk_autoload_0 addr=0x02338a3c name=FS_SeekFile

#include "include/fs_command.h"

#pragma thumb on

BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking);

BOOL FS_SeekFile(FSFile *file, int offset, int from)
{
    FSArgumentForSeekFile arg[1];

    file->argument = arg;
    arg->offset = offset;
    arg->from = from;
    return FSi_SendCommand(file, FS_COMMAND_SEEKFILE, TRUE);
}
