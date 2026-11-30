// decomp: module=unk_autoload_0 addr=0x0233846c name=FSi_ReleaseCommand
// Ends the command running on `file`: unlinks it from the archive's pending
// list, records the result and wakes any thread waiting on the file.

#include "include/fs_command.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/fs/fs.h"

#pragma thumb on

void FSi_ReleaseCommand(FSFile *file, FSResult result)
{
    u32 enabled = OS_DisableInterrupts();
    FSArchive *arc = file->arc;
    FSCommandType command;

    if (arc != NULL) {
        FSFile **link = &arc->list;

        while (*link != NULL) {
            if (*link == file) {
                *link = file->next;
                break;
            }
            link = &(*link)->next;
        }
        file->next = NULL;
    }

    command = (FSCommandType)(u8)(file->stat >> FS_FILE_STATUS_CMD_SHIFT);
    if (!FSi_IsEventCommand(command)) {
        arc->command = command;
        arc->result = result;
    }

    file->error = result;
    file->stat &= ~FS_FILE_STATUS_RELEASE_MASK;
    OS_WakeupThread(&file->queue);
    OS_RestoreInterrupts(enabled);
}
