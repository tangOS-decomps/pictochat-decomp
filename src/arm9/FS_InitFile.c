// decomp: module=unk_autoload_0 addr=0x02338a20 name=FS_InitFile
#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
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
