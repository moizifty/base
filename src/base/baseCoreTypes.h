#ifndef BASE_CORE_TYPES_H
#define BASE_CORE_TYPES_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "baseCtxCrack.h"

#define metagen_introspect(...)

#define null NULL

#if COMPILER_MSVC
# define threadlocal __declspec(thread)
#elif COMPILER_CLANG
# define threadlocal __thread
#elif COMPILER_GCC
# define threadlocal __thread
#endif

#define global extern
#define baseinline static inline
#if OS_WIN32 == 1
#pragma section(".ronly", read)
#pragma comment(linker, "/SECTION:.ronly,R")
#define readonly __declspec(allocate(".ronly"))
#elif OS_LINUX == 1
#define readonly __attribute__((section(".ronly"), used))
#else 
#error readonly needs to be defined for the platform
#endif

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef struct ArrayView
{
    void *data;
    u64 len;
    u64 elemSize;
}ArrayView;

metagen_introspect()
typedef struct str8
{
    u8 *data;
    u64 len;
}str8;

typedef struct str16
{
    u16 *data;
    u64 len;
}str16;

typedef struct str32
{
    u32 *data;
    u64 len;
}str32;

metagen_introspect()
typedef struct DateTime
{
    u16 year;
    u8 month; // 1 - 12
    u8 dayOfWeek; // 1 - 7
    u8 day; // 1 - 31
    u8 hour; // 0 - 23
    u8 min; // 0 - 59
    u8 sec; // 0 - 59
    u16 milli; // 0 - 999;
}DateTime;

metagen_introspect()
typedef struct U16
{
    union
    {
        u16 i;
        u8 v[2];
        struct
        {
            u8 low;
            u8 high;
        };
    };
}U16;

metagen_introspect()
typedef struct I16
{
    union
    {
        i16 i;
        i8 v[2];
        struct
        {
            i8 low;
            i8 high;
        };
    };
}I16;

metagen_introspect()
typedef struct U32
{
    union
    {
        u32 i;
        u8 v[sizeof(u32)];
    };
}U32;

metagen_introspect()
typedef struct I32
{
    union
    {
        i32 i;
        i8 v[sizeof(i32)];
    };
}I32;

metagen_introspect()
typedef struct U64
{
    union
    {
        u64 i;
        u8 v[sizeof(u64)];
    };
}U64;

metagen_introspect()
typedef struct I64
{
    union
    {
        i64 i;
        i8 v[sizeof(i64)];
    };
}I64;
#endif
