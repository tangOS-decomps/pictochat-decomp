#ifndef FS_COMMAND_H
#define FS_COMMAND_H

// TWL SDK fs_command.c: file commands are queued on an FSFile and translated
// into calls through the owning archive's procedure table.

#include "include/game_common.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int FSResult;

enum {
    FS_RESULT_SUCCESS = 0,
    FS_RESULT_FAILURE = 1,
    FS_RESULT_BUSY = 2,
    FS_RESULT_CANCELED = 3,
    FS_RESULT_UNSUPPORTED = 4,
    FS_RESULT_PROC_ASYNC = 0x100
};

typedef enum FSCommandType {
    FS_COMMAND_READFILE = 0,
    FS_COMMAND_WRITEFILE = 1,
    FS_COMMAND_SEEKDIR = 2,
    FS_COMMAND_READDIR = 3,
    FS_COMMAND_FINDPATH = 4,
    FS_COMMAND_GETPATH = 5,
    FS_COMMAND_OPENFILEFAST = 6,
    FS_COMMAND_OPENFILEDIRECT = 7,
    FS_COMMAND_CLOSEFILE = 8,
    FS_COMMAND_ACTIVATE = 9,
    FS_COMMAND_IDLE = 10,
    FS_COMMAND_SUSPEND = 11,
    FS_COMMAND_RESUME = 12,
    FS_COMMAND_OPENFILE = 13,
    FS_COMMAND_SEEKFILE = 14,
    FS_COMMAND_GETFILELENGTH = 15,
    FS_COMMAND_GETFILEPOSITION = 16,
    FS_COMMAND_MOUNT = 17,
    FS_COMMAND_UNMOUNT = 18,
    FS_COMMAND_GETARCHIVECAPS = 19,
    FS_COMMAND_CREATEFILE = 20,
    FS_COMMAND_DELETEFILE = 21,
    FS_COMMAND_RENAMEFILE = 22,
    FS_COMMAND_GETPATHINFO = 23,
    FS_COMMAND_SETPATHINFO = 24,
    FS_COMMAND_CREATEDIRECTORY = 25,
    FS_COMMAND_DELETEDIRECTORY = 26,
    FS_COMMAND_RENAMEDIRECTORY = 27,
    FS_COMMAND_GETARCHIVERESOURCE = 28,
    FS_COMMAND_UNUSED_29 = 29,
    FS_COMMAND_FLUSHFILE = 30,
    FS_COMMAND_SETFILELENGTH = 31,
    FS_COMMAND_OPENDIRECTORY = 32,
    FS_COMMAND_CLOSEDIRECTORY = 33,
    FS_COMMAND_SETSEEKCACHE = 34,
    FS_COMMAND_MAX = 35,
    FS_COMMAND_INVALIDATE = 35
} FSCommandType;

// FSFile.stat: low bits are flags, bits 8-15 the command in progress.
#define FS_FILE_STATUS_BUSY          0x01
#define FS_FILE_STATUS_CANCEL        0x02
#define FS_FILE_STATUS_BLOCKING      0x04
#define FS_FILE_STATUS_ASYNC_DONE    0x08
#define FS_FILE_STATUS_OPERATING     0x40
#define FS_FILE_STATUS_RELEASE_MASK  0xcf   // flags cleared when a command ends
#define FS_FILE_STATUS_CMD_SHIFT     8

struct FSArchive;

typedef struct FSFile {
    struct FSFile *next;
    u32 unk_04;
    struct FSArchive *arc;
    u32 stat;
    void *argument;
    FSResult error;
    OSThreadQueue queue;
    u8 unk_20[0x28];
} FSFile;

// FSArchive.flag
#define FS_ARCHIVE_FLAG_SUSPEND    0x08
#define FS_ARCHIVE_FLAG_RUNNING    0x10
#define FS_ARCHIVE_FLAG_CANCELING  0x20
#define FS_ARCHIVE_FLAG_SUSPENDING 0x40

typedef struct FSArchive {
    u8 unk_00[8];
    FSFile *list;            // files with a command pending on this archive
    OSThreadQueue queue;     // threads waiting for a suspend to complete
    u32 flag;
    u32 command;             // last non-event command and its result
    FSResult result;
    u8 unk_20[4];
    const struct FSArchiveProcs *vtbl;
} FSArchive;

// Per-command arguments, stored at FSFile.argument while a command runs.
typedef struct FSArgumentForReadFile { void *buffer; u32 length; } FSArgumentForReadFile;
typedef struct FSArgumentForWriteFile { const void *buffer; u32 length; } FSArgumentForWriteFile;
typedef struct FSArgumentForSeekDirectory { u32 id; u32 position; } FSArgumentForSeekDirectory;
typedef struct FSArgumentForReadDirectory { void *info; } FSArgumentForReadDirectory;
typedef struct FSArgumentForFindPath { u32 baseid; const char *relpath; u32 target_id; BOOL target_is_directory; } FSArgumentForFindPath;
typedef struct FSArgumentForGetPath { BOOL is_directory; char *buffer; u32 length; } FSArgumentForGetPath;
typedef struct FSArgumentForOpenFileFast { u32 id; u32 mode; } FSArgumentForOpenFileFast;
typedef struct FSArgumentForOpenFileDirect { u32 id; u32 top; u32 bottom; } FSArgumentForOpenFileDirect;
typedef struct FSArgumentForOpenFile { u32 baseid; const char *relpath; u32 mode; } FSArgumentForOpenFile;
typedef struct FSArgumentForSeekFile { int offset; int from; } FSArgumentForSeekFile;
typedef struct FSArgumentForGetFileLength { u32 length; } FSArgumentForGetFileLength;
typedef struct FSArgumentForGetFilePosition { u32 position; } FSArgumentForGetFilePosition;
typedef struct FSArgumentForGetArchiveCaps { u32 caps; } FSArgumentForGetArchiveCaps;
typedef struct FSArgumentForCreateFile { u32 baseid; const char *relpath; u32 permit; } FSArgumentForCreateFile;
typedef struct FSArgumentForDeleteFile { u32 baseid; const char *relpath; } FSArgumentForDeleteFile;
typedef struct FSArgumentForRenameFile { u32 baseid_src; const char *relpath_src; u32 baseid_dst; const char *relpath_dst; } FSArgumentForRenameFile;
typedef struct FSArgumentForGetPathInfo { u32 baseid; const char *relpath; void *info; } FSArgumentForGetPathInfo;
typedef struct FSArgumentForSetPathInfo { u32 baseid; const char *relpath; void *info; } FSArgumentForSetPathInfo;
typedef struct FSArgumentForCreateDirectory { u32 baseid; const char *relpath; u32 permit; } FSArgumentForCreateDirectory;
typedef struct FSArgumentForDeleteDirectory { u32 baseid; const char *relpath; } FSArgumentForDeleteDirectory;
typedef struct FSArgumentForRenameDirectory { u32 baseid_src; const char *relpath_src; u32 baseid_dst; const char *relpath_dst; } FSArgumentForRenameDirectory;
typedef struct FSArgumentForGetArchiveResource { void *resource; } FSArgumentForGetArchiveResource;
typedef struct FSArgumentForSetFileLength { u32 length; } FSArgumentForSetFileLength;
typedef struct FSArgumentForOpenDirectory { u32 baseid; const char *relpath; u32 mode; } FSArgumentForOpenDirectory;
typedef struct FSArgumentForSetSeekCache { void *buffer; u32 size; } FSArgumentForSetSeekCache;

// One entry per FSCommandType; NULL means the archive does not support it.
typedef struct FSArchiveProcs {
    FSResult (*ReadFile)(FSArchive *arc, FSFile *file, void *buffer, u32 *length);
    FSResult (*WriteFile)(FSArchive *arc, FSFile *file, const void *buffer, u32 *length);
    FSResult (*SeekDirectory)(FSArchive *arc, FSFile *file, u32 id, u32 position);
    FSResult (*ReadDirectory)(FSArchive *arc, FSFile *file, void *info);
    FSResult (*FindPath)(FSArchive *arc, u32 baseid, const char *relpath, u32 *target_id, BOOL target_is_directory);
    FSResult (*GetPath)(FSArchive *arc, FSFile *file, BOOL is_directory, char *buffer, u32 *length);
    FSResult (*OpenFileFast)(FSArchive *arc, FSFile *file, u32 id, u32 mode);
    FSResult (*OpenFileDirect)(FSArchive *arc, FSFile *file, u32 top, u32 bottom, u32 *id);
    FSResult (*CloseFile)(FSArchive *arc, FSFile *file);
    void (*Activate)(FSArchive *arc);
    void (*Idle)(FSArchive *arc);
    void (*Suspend)(FSArchive *arc);
    void (*Resume)(FSArchive *arc);
    FSResult (*OpenFile)(FSArchive *arc, FSFile *file, u32 baseid, const char *relpath, u32 mode);
    FSResult (*SeekFile)(FSArchive *arc, FSFile *file, int *offset, int from);
    FSResult (*GetFileLength)(FSArchive *arc, FSFile *file, u32 *length);
    FSResult (*GetFilePosition)(FSArchive *arc, FSFile *file, u32 *position);
    void (*Mount)(FSArchive *arc);
    void (*Unmount)(FSArchive *arc);
    FSResult (*GetArchiveCaps)(FSArchive *arc, u32 *caps);
    FSResult (*CreateFile)(FSArchive *arc, u32 baseid, const char *relpath, u32 permit);
    FSResult (*DeleteFile)(FSArchive *arc, u32 baseid, const char *relpath);
    FSResult (*RenameFile)(FSArchive *arc, u32 baseid_src, const char *relpath_src, u32 baseid_dst, const char *relpath_dst);
    FSResult (*GetPathInfo)(FSArchive *arc, u32 baseid, const char *relpath, void *info);
    FSResult (*SetPathInfo)(FSArchive *arc, u32 baseid, const char *relpath, void *info);
    FSResult (*CreateDirectory)(FSArchive *arc, u32 baseid, const char *relpath, u32 permit);
    FSResult (*DeleteDirectory)(FSArchive *arc, u32 baseid, const char *relpath);
    FSResult (*RenameDirectory)(FSArchive *arc, u32 baseid_src, const char *relpath_src, u32 baseid_dst, const char *relpath_dst);
    FSResult (*GetArchiveResource)(FSArchive *arc, void *resource);
    void *unused_29;
    FSResult (*FlushFile)(FSArchive *arc, FSFile *file);
    FSResult (*SetFileLength)(FSArchive *arc, FSFile *file, u32 length);
    FSResult (*OpenDirectory)(FSArchive *arc, FSFile *file, u32 baseid, const char *relpath, u32 mode);
    FSResult (*CloseDirectory)(FSArchive *arc, FSFile *file);
    FSResult (*SetSeekCache)(FSArchive *arc, FSFile *file, void *buffer, u32 size);
} FSArchiveProcs;

FSResult FSi_WaitForArchiveCompletion(FSFile *file, FSResult result);
void FSi_ReleaseCommand(FSFile *file, FSResult result);

BOOL FSi_IsEventCommand(FSCommandType command);
FSResult FSi_TranslateCommand(FSFile *file, FSCommandType command);
void FS_InitFile(FSFile *file);

static inline FSCommandType FSi_GetCurrentCommand(FSFile *file)
{
    return (FSCommandType)((file->stat >> FS_FILE_STATUS_CMD_SHIFT) & 0xff);
}

static inline BOOL FS_IsCanceling(volatile const FSFile *file)
{
    return (file->stat & FS_FILE_STATUS_CANCEL) != 0;
}

#ifdef __cplusplus
}
#endif

#endif // FS_COMMAND_H
