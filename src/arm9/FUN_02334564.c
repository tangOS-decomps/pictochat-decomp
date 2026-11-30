// decomp: module=unk_autoload_0 addr=0x02334564 name=FUN_02334564
#include "include/msl_printf.h"

/* sprintf: vsnprintf with no length limit. */
int FUN_02334564(char *s, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    return FUN_02334528(s, -1, format, args);
}
