// flags: -O4,p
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

void *memset(void *dst, int c, size_t n)
{
    __fill_mem((unsigned char *)dst, c, n);
    return dst;
}

// memchr-style byte search: scans n bytes from s for the byte value c,
// returning a pointer to the first match or NULL. The `if (n != 0) { do
// {...} while(--n) } return 0;` shape (rather than an early `if (n==0)
// return 0;`) matters for the match: it lets the compiler share a single
// tail `movs r0,#0; bx lr` between the "n was zero" and "loop exhausted"
// paths instead of emitting two copies.
void *memchr(const void *s, int c, size_t n) {
    const unsigned char *p = s;
    unsigned char ch = (unsigned char)c;
    if (n != 0) {
        do {
            if (*p++ == ch) {
                return (void *)(p - 1);
            }
        } while (--n != 0);
    }
    return 0;
}

// memcmp-style ordering comparator: returns 0 if the first n bytes of p0/p1
// are equal, else -1/1 by unsigned byte magnitude at the first mismatch
// (not a general difference like libc memcmp). The `if (p0[-1] < p1[-1])
// return -1; return 1;` polarity (rather than the more natural `>=` first)
// matters for the match - it decides which branch falls straight through
// to its own `pop {r3,r4}; bx lr` vs which one is reached by the bhs
// branch.
int memcmp(const void *a, const void *b, size_t n) {
    const unsigned char *p0 = a;
    const unsigned char *p1 = b;
    if (n != 0) {
        do {
            if (*p0++ != *p1++) {
                if (p0[-1] < p1[-1]) {
                    return -1;
                }
                return 1;
            }
        } while (--n != 0);
    }
    return 0;
}
