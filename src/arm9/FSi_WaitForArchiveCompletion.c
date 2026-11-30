// decomp: module=unk_autoload_0 addr=0x023384d0 name=FSi_WaitForArchiveCompletion
// For a blocking caller: if the archive finished asynchronously, sleep until
// the completion flag is set and take the result stored on the file.

#include "include/fs_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/fs/fs.h"

#pragma thumb on

FSResult FSi_WaitForArchiveCompletion(FSFile *file, FSResult result)
{
    if (result == FS_RESULT_PROC_ASYNC) {
        u32 enabled = OS_DisableInterrupts();

        while (!(file->stat & FS_FILE_STATUS_ASYNC_DONE)) {
            OS_SleepThread(&file->queue);
        }
        OS_RestoreInterrupts(enabled);

        file->stat &= ~FS_FILE_STATUS_ASYNC_DONE;
        result = file->error;
    }
    return result;
}
