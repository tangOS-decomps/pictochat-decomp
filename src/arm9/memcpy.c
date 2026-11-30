#include "include/msl_string.h"

// MSL's byte-at-a-time copy (dst, src, n). It returns the original dst
// pointer, as the C standard requires - hence a separate walking pointer `d` (not
// mutating `dst` itself) so r0 is left untouched by the loop and still
// holds the caller's original pointer at return. The Thumb1 LDRSB
// register+register-only addressing (no immediate-offset form) is why the
// real binary's loop carries a permanently-zero index register alongside
// the incrementing src pointer - that's just how a plain `*src++` compiles
// here for a signed-char source, not anything the source needs to spell
// out.
void *memcpy(void *dst, const void *src, size_t n) {
    char *d = dst;
    const char *s = src;
    if (n != 0) {
        do {
            *d++ = *s++;
        } while (--n != 0);
    }
    return dst;
}
