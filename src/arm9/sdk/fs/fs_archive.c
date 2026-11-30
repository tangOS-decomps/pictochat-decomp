// flags: -O4,p
#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"
#include "include/nitro/os/system.h"

#pragma push
// Picks the next command to run on an archive. Cancelled commands are
// released first; an idle archive is activated before its first command and
// told to idle once the queue drains, and a pending suspend completes there.
// `owner` is TRUE when the caller is the one currently driving the queue.

#pragma thumb on

FSFile *FSi_NextCommand(FSArchive *arc, BOOL owner)
{
    FSFile *next = NULL;
    u32 enabled = OS_DisableInterrupts();

    if (arc->flag & FS_ARCHIVE_FLAG_CANCELING) {
        FSFile *p = arc->list;
        FSFile *q;

        arc->flag &= ~FS_ARCHIVE_FLAG_CANCELING;
        for (; p != NULL; p = q) {
            q = p->next;
            if (FS_IsCanceling(p)) {
                FSi_ReleaseCommand(p, FS_RESULT_CANCELED);
                if (q == NULL) {
                    q = arc->list;
                }
            }
        }
    }
    OS_RestoreInterrupts(enabled);

    enabled = OS_DisableInterrupts();
    if (!(arc->flag & FS_ARCHIVE_FLAG_SUSPENDING) && !(arc->flag & FS_ARCHIVE_FLAG_SUSPEND) && arc->list != NULL) {
        BOOL isStart = (arc->flag & FS_ARCHIVE_FLAG_RUNNING) ? FALSE : TRUE;

        if (isStart) {
            arc->flag |= FS_ARCHIVE_FLAG_RUNNING;
        }
        OS_RestoreInterrupts(enabled);

        if (isStart) {
            FSi_TranslateCommand(arc->list, FS_COMMAND_ACTIVATE);
        }

        enabled = OS_DisableInterrupts();
        if (owner || isStart) {
            next = arc->list;
            next->stat |= FS_FILE_STATUS_OPERATING;
        }
        if (owner && (next->stat & FS_FILE_STATUS_BLOCKING)) {
            OS_WakeupThread(&next->queue);
            next = NULL;
        }
        OS_RestoreInterrupts(enabled);
    } else {
        if (owner) {
            if (arc->flag & FS_ARCHIVE_FLAG_RUNNING) {
                FSFile tmp;

                FS_InitFile(&tmp);
                tmp.arc = arc;
                arc->flag &= ~FS_ARCHIVE_FLAG_RUNNING;
                FSi_TranslateCommand(&tmp, FS_COMMAND_IDLE);
            }
            if (arc->flag & FS_ARCHIVE_FLAG_SUSPENDING) {
                arc->flag &= ~FS_ARCHIVE_FLAG_SUSPENDING;
                arc->flag |= FS_ARCHIVE_FLAG_SUSPEND;
                OS_WakeupThread(&arc->queue);
            }
        }
        OS_RestoreInterrupts(enabled);
    }

    return next;
}
#pragma pop

#pragma push
// Runs queued commands back to back until one goes asynchronous, the queue
// empties, or the next one belongs to a blocking caller (which is woken to
// run it on its own thread).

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
#pragma pop

#pragma push
// A blocking caller sleeps until its command reaches the front of the queue,
// runs it on its own thread, then hands the queue on.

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
#pragma pop

// Queues `command` on `file` behind any commands already pending on its
// archive. A blocking caller runs it to completion here; otherwise the queue
// is kicked and the command finishes asynchronously.

#define FS_ARCHIVE_FLAG_UNLOADING 0x80
#define FS_RESULT_INVALID_PARAMETER 6

BOOL FSi_SendCommand(FSFile *file, FSCommandType command, BOOL blocking)
{
    FSArchive *arc = file->arc;
    BOOL result = FALSE;
    BOOL busy = (BOOL)((file->stat & FS_FILE_STATUS_BUSY) != 0);

    // Issuing a second command on a busy file is a fatal programming error.
    // The flag is materialised before the test in the ROM; in C only the
    // (BOOL) cast of the != keeps it (a bare != or a ?: folds into the branch).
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
