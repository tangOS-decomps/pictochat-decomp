#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"

#pragma thumb on

BOOL FS_SeekFile(FSFile *file, s32 offset, int from)
{
    FSArgumentForSeekFile arg[1];

    file->argument = arg;
    arg->offset = offset;
    arg->from = from;
    return FSi_SendCommand(file, FS_COMMAND_SEEKFILE, TRUE);
}
