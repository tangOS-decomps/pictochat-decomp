// decomp: module=unk_autoload_0 addr=0x023388b4 name=FSi_ExecuteAsyncCommand
// Runs queued commands back to back until one goes asynchronous, the queue
// empties, or the next one belongs to a blocking caller (which is woken to
// run it on its own thread).

#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

#pragma thumb on

void FSi_ExecuteAsyncCommand(FSFile *file)
{
    FSArchive *const arc = file->arc;

    while (file != NULL) {
        u32 enabled = OS_DisableInterrupts();

        file->stat |= FS_FILE_STATUS_OPERATING;
        if (file->stat & FS_FILE_STATUS_BLOCKING) {
            OS_WakeupThread(&file->queue);
            file = NULL;
        }
        OS_RestoreInterrupts(enabled);

        if (file == NULL) {
            break;
        }
        if (FSi_TranslateCommand(file, FSi_GetCurrentCommand(file)) == FS_RESULT_PROC_ASYNC) {
            break;
        }
        file = FSi_NextCommand(arc, TRUE);
    }
}
