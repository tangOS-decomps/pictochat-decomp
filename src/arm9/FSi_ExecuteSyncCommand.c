// decomp: module=unk_autoload_0 addr=0x02338908 name=FSi_ExecuteSyncCommand
// A blocking caller sleeps until its command reaches the front of the queue,
// runs it on its own thread, then hands the queue on.

#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

#pragma thumb on

void FSi_ExecuteSyncCommand(FSFile *file)
{
    FSArchive *const arc = file->arc;
    u32 enabled = OS_DisableInterrupts();

    while (!(file->stat & FS_FILE_STATUS_OPERATING)) {
        OS_SleepThread(&file->queue);
    }
    OS_RestoreInterrupts(enabled);

    FSi_ReleaseCommand(file, FSi_TranslateCommand(file, FSi_GetCurrentCommand(file)));

    {
        FSFile *next = FSi_NextCommand(arc, TRUE);

        if (next != NULL) {
            FSi_ExecuteAsyncCommand(next);
        }
    }
}
