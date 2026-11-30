#ifndef MSL_STRING_H
#define MSL_STRING_H

/* The MSL C library string functions the game links (string.h and wchar.h).
   wchar_t is 16 bits on this target; the game keeps its text in UTF-16. */

typedef unsigned int size_t;
typedef unsigned short wchar_t;

void *memset(void *dst, int c, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
void *memchr(const void *s, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);
char *FUN_023345d0(const char *s, int c);   /* strchr */
size_t strlen(const char *s);
char *strncpy(char *dst, const char *src, size_t n);

size_t wcslen(const wchar_t *s);
wchar_t *wcscpy(wchar_t *dst, const wchar_t *src);
wchar_t *wcsncpy(wchar_t *dst, const wchar_t *src, size_t n);
wchar_t *wcscat(wchar_t *dst, const wchar_t *src);
wchar_t *wcschr(const wchar_t *s, wchar_t c);
int wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n);
int __mbtowc_noconv(wchar_t *pwc, const char *s, size_t n);
int wctomb(char *s, wchar_t wchar);
size_t wcstombs(char *s, const wchar_t *pwcs, size_t n);

/* MSL internals */
void __fill_mem(unsigned char *dst, int c, size_t n);

#endif
