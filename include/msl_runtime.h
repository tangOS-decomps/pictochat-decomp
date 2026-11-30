#ifndef MSL_RUNTIME_H
#define MSL_RUNTIME_H

/* The MSL runtime helpers (the compiler's division and long-long support)
   that code here calls by name. */

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 _s32_div_f(s32 a, s32 b);   // returns the remainder in r1

#ifdef __cplusplus
}
#endif

#endif // MSL_RUNTIME_H
