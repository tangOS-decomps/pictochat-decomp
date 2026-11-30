#include "include/msl_string.h"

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
