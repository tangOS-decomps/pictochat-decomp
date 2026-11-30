// flags: -O4,p
#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

#pragma push
// Event commands notify the archive; they never carry a file result.

#pragma thumb on

BOOL FSi_IsEventCommand(FSCommandType command)
{
    return command == FS_COMMAND_ACTIVATE
        || command == FS_COMMAND_IDLE
        || command == FS_COMMAND_SUSPEND
        || command == FS_COMMAND_RESUME
        || command == FS_COMMAND_MOUNT
        || command == FS_COMMAND_UNMOUNT
        || command == FS_COMMAND_INVALIDATE;
}
#pragma pop

#pragma push
// Ends the command running on `file`: unlinks it from the archive's pending
// list, records the result and wakes any thread waiting on the file.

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
#pragma pop

#pragma push
// For a blocking caller: if the archive finished asynchronously, sleep until
// the completion flag is set and take the result stored on the file.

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
#pragma pop

#pragma push
// Runs the command queued on `file` through its archive's procedure table,
// then finishes it: blocking callers wait for an asynchronous completion,
// otherwise the command is released unless it is still in flight.

#pragma thumb on

#define FS_ARG(type) type *arg = (type *)file->argument

FSResult FSi_TranslateCommand(FSFile *file, FSCommandType command)
{
    FSResult result;
    FSArchive *const arc = file->arc;
    const FSArchiveProcs *procs = arc->vtbl;

    if ((u32)command >= FS_COMMAND_MAX) {
        result = FS_RESULT_UNSUPPORTED;
    } else if (((void *const *)procs)[command] == NULL) {
        result = FS_RESULT_UNSUPPORTED;
    } else {
        switch (command) {
        case FS_COMMAND_READFILE: {
            FS_ARG(FSArgumentForReadFile);
            result = procs->ReadFile(arc, file, arg->buffer, &arg->length);
            break;
        }
        case FS_COMMAND_WRITEFILE: {
            FS_ARG(FSArgumentForWriteFile);
            result = procs->WriteFile(arc, file, arg->buffer, &arg->length);
            break;
        }
        case FS_COMMAND_SEEKDIR: {
            FS_ARG(FSArgumentForSeekDirectory);
            result = procs->SeekDirectory(arc, file, arg->id, arg->position);
            break;
        }
        case FS_COMMAND_READDIR: {
            FS_ARG(FSArgumentForReadDirectory);
            result = procs->ReadDirectory(arc, file, arg->info);
            break;
        }
        case FS_COMMAND_FINDPATH: {
            FS_ARG(FSArgumentForFindPath);
            result = procs->FindPath(arc, arg->baseid, arg->relpath, &arg->target_id, arg->target_is_directory);
            break;
        }
        case FS_COMMAND_GETPATH: {
            FS_ARG(FSArgumentForGetPath);
            result = procs->GetPath(arc, file, arg->is_directory, arg->buffer, &arg->length);
            break;
        }
        case FS_COMMAND_OPENFILEFAST: {
            FS_ARG(FSArgumentForOpenFileFast);
            result = procs->OpenFileFast(arc, file, arg->id, arg->mode);
            break;
        }
        case FS_COMMAND_OPENFILEDIRECT: {
            FS_ARG(FSArgumentForOpenFileDirect);
            result = procs->OpenFileDirect(arc, file, arg->top, arg->bottom, &arg->id);
            break;
        }
        case FS_COMMAND_CLOSEFILE:
            result = procs->CloseFile(arc, file);
            break;
        case FS_COMMAND_ACTIVATE:
            procs->Activate(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_IDLE:
            procs->Idle(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_SUSPEND:
            procs->Suspend(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_RESUME:
            procs->Resume(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_OPENFILE: {
            FS_ARG(FSArgumentForOpenFile);
            result = procs->OpenFile(arc, file, arg->baseid, arg->relpath, arg->mode);
            break;
        }
        case FS_COMMAND_SEEKFILE: {
            FS_ARG(FSArgumentForSeekFile);
            result = procs->SeekFile(arc, file, &arg->offset, arg->from);
            break;
        }
        case FS_COMMAND_GETFILELENGTH: {
            FS_ARG(FSArgumentForGetFileLength);
            result = procs->GetFileLength(arc, file, &arg->length);
            break;
        }
        case FS_COMMAND_GETFILEPOSITION: {
            FS_ARG(FSArgumentForGetFilePosition);
            result = procs->GetFilePosition(arc, file, &arg->position);
            break;
        }
        case FS_COMMAND_MOUNT:
            procs->Mount(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_UNMOUNT:
            procs->Unmount(arc);
            return FS_RESULT_SUCCESS;
        case FS_COMMAND_GETARCHIVECAPS: {
            FS_ARG(FSArgumentForGetArchiveCaps);
            result = procs->GetArchiveCaps(arc, &arg->caps);
            break;
        }
        case FS_COMMAND_CREATEFILE: {
            FS_ARG(FSArgumentForCreateFile);
            result = procs->CreateFile(arc, arg->baseid, arg->relpath, arg->permit);
            break;
        }
        case FS_COMMAND_DELETEFILE: {
            FS_ARG(FSArgumentForDeleteFile);
            result = procs->DeleteFile(arc, arg->baseid, arg->relpath);
            break;
        }
        case FS_COMMAND_RENAMEFILE: {
            FS_ARG(FSArgumentForRenameFile);
            result = procs->RenameFile(arc, arg->baseid_src, arg->relpath_src, arg->baseid_dst, arg->relpath_dst);
            break;
        }
        case FS_COMMAND_GETPATHINFO: {
            FS_ARG(FSArgumentForGetPathInfo);
            result = procs->GetPathInfo(arc, arg->baseid, arg->relpath, arg->info);
            break;
        }
        case FS_COMMAND_SETPATHINFO: {
            FS_ARG(FSArgumentForSetPathInfo);
            result = procs->SetPathInfo(arc, arg->baseid, arg->relpath, arg->info);
            break;
        }
        case FS_COMMAND_CREATEDIRECTORY: {
            FS_ARG(FSArgumentForCreateDirectory);
            result = procs->CreateDirectory(arc, arg->baseid, arg->relpath, arg->permit);
            break;
        }
        case FS_COMMAND_DELETEDIRECTORY: {
            FS_ARG(FSArgumentForDeleteDirectory);
            result = procs->DeleteDirectory(arc, arg->baseid, arg->relpath);
            break;
        }
        case FS_COMMAND_RENAMEDIRECTORY: {
            FS_ARG(FSArgumentForRenameDirectory);
            result = procs->RenameDirectory(arc, arg->baseid_src, arg->relpath_src, arg->baseid_dst, arg->relpath_dst);
            break;
        }
        case FS_COMMAND_GETARCHIVERESOURCE: {
            FS_ARG(FSArgumentForGetArchiveResource);
            result = procs->GetArchiveResource(arc, arg->resource);
            break;
        }
        case FS_COMMAND_FLUSHFILE:
            result = procs->FlushFile(arc, file);
            break;
        case FS_COMMAND_SETFILELENGTH: {
            FS_ARG(FSArgumentForSetFileLength);
            result = procs->SetFileLength(arc, file, arg->length);
            break;
        }
        case FS_COMMAND_OPENDIRECTORY: {
            FS_ARG(FSArgumentForOpenDirectory);
            result = procs->OpenDirectory(arc, file, arg->baseid, arg->relpath, arg->mode);
            break;
        }
        case FS_COMMAND_CLOSEDIRECTORY:
            result = procs->CloseDirectory(arc, file);
            break;
        case FS_COMMAND_SETSEEKCACHE: {
            FS_ARG(FSArgumentForSetSeekCache);
            result = procs->SetSeekCache(arc, file, arg->buffer, arg->size);
            break;
        }
        default:
            result = FS_RESULT_UNSUPPORTED;
            break;
        }
    }

    if (!FSi_IsEventCommand(command)) {
        if (file->stat & FS_FILE_STATUS_BLOCKING) {
            result = FSi_WaitForArchiveCompletion(file, result);
        } else if (result != FS_RESULT_PROC_ASYNC) {
            FSi_ReleaseCommand(file, result);
        }
    }
    return result;
}
#pragma pop
