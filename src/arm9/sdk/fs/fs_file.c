// flags: -O4,p
#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"

#pragma push
#pragma opt_propagation off
/* opt_propagation off keeps the zero in one register, and the command bits are
   or'ed onto that register (orrs r1, r2) rather than loaded as a constant. */
void FS_InitFile(FSFile *file)
{
    u32 status = 0;

    file->arc = NULL;
    file->unk_04 = 0;
    file->next = NULL;
    file->queue.tail = NULL;
    file->queue.head = NULL;
    file->stat = (FS_COMMAND_INVALIDATE << FS_FILE_STATUS_CMD_SHIFT) | status;
    file->argument = NULL;
    file->error = FS_RESULT_SUCCESS;
}
#pragma pop

#pragma push
#pragma thumb on

BOOL FS_SeekFile(FSFile *file, s32 offset, int from)
{
    FSArgumentForSeekFile arg[1];

    file->argument = arg;
    arg->offset = offset;
    arg->from = from;
    return FSi_SendCommand(file, FS_COMMAND_SEEKFILE, TRUE);
}
#pragma pop

#pragma push
// Returns the number of bytes read, or -1 when the arguments were rejected.

#pragma thumb on

#define FS_RESULT_INVALID_PARAMETER 6

s32 FS_ReadFile(FSFile *file, void *buffer, s32 length)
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
#pragma pop
