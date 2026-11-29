//cpp
// decomp: module=unk_autoload_0 addr=0x0233895c name=FSi_SendCommand
// Queues `command` on `file` behind any commands already pending on its
// archive. A blocking caller runs it to completion here; otherwise the queue
// is kicked and the command finishes asynchronously.

#include "include/fs_command.h"

extern "C" {

void OSi_TerminateAfterExitHook(void);
FSFile *FSi_NextCommand(FSArchive *arc, BOOL owner);
void FSi_ExecuteSyncCommand(FSFile *file);
void FSi_ExecuteAsyncCommand(FSFile *file);

#define FS_ARCHIVE_FLAG_UNLOADING 0x80
#define FS_RESULT_INVALID_PARAMETER 6

BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking)
{
    FSArchive *arc = file->arc;
    BOOL result = FALSE;
    BOOL busy = (file->stat & FS_FILE_STATUS_BUSY) ? TRUE : result;

    // Issuing a second command on a busy file is a fatal programming error.
    if (busy) {
        OSi_TerminateAfterExitHook();
    }
    if (arc == NULL) {
        file->error = FS_RESULT_INVALID_PARAMETER;
        return FALSE;
    }

    file->error = FS_RESULT_BUSY;
    u32 *stat = &file->stat;
    *stat = (*stat & ~(0xff << FS_FILE_STATUS_CMD_SHIFT)) | (command << FS_FILE_STATUS_CMD_SHIFT) | FS_FILE_STATUS_BUSY;
    file->next = NULL;
    if (blocking) {
        *stat |= FS_FILE_STATUS_BLOCKING;
    }

    u32 enabled = OS_DisableInterrupts();
    if (arc->flag & FS_ARCHIVE_FLAG_UNLOADING) {
        FSi_ReleaseCommand(file, FS_RESULT_CANCELED);
    } else {
        FSFile **link = &arc->list;
        while (*link != NULL) {
            link = &(*link)->next;
        }
        *link = file;
    }
    OS_RestoreInterrupts(enabled);

    if (file->error != FS_RESULT_CANCELED) {
        FSFile *next = FSi_NextCommand(arc, FALSE);
        if (blocking) {
            FSi_ExecuteSyncCommand(file);
            result = file->error == FS_RESULT_SUCCESS;
        } else {
            if (next != NULL) {
                FSi_ExecuteAsyncCommand(next);
            }
            result = TRUE;
        }
    }
    return result;
}

}
