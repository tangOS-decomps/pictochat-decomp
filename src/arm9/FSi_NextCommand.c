// decomp: module=unk_autoload_0 addr=0x0233879c name=FSi_NextCommand
// Picks the next command to run on an archive. Cancelled commands are
// released first; an idle archive is activated before its first command and
// told to idle once the queue drains, and a pending suspend completes there.
// `owner` is TRUE when the caller is the one currently driving the queue.

#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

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
