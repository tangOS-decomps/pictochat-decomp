// decomp: module=unk_autoload_0 addr=0x0233844c name=FSi_IsEventCommand
// Event commands notify the archive; they never carry a file result.

#include "include/fs_command.h"
#include "include/nitro/fs/fs.h"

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
