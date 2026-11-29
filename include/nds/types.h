#ifndef NDS_TYPES_H
#define NDS_TYPES_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef unsigned long long u64;

typedef signed char    s8;
typedef signed short   s16;
typedef signed int     s32;
typedef signed long long s64;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile u64  vu64;

typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;
typedef volatile s64  vs64;

typedef int BOOL;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifndef NULL
#define NULL 0
#endif

#define REG32(addr) (*(vu32 *)(addr))
#define REG16(addr) (*(vu16 *)(addr))
#define REG8(addr)  (*(vu8 *)(addr))

#endif // NDS_TYPES_H
