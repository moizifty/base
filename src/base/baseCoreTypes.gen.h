/*********************************************************************
 * Generated File
 * Input: './base/base/baseCoreTypes.h'
 * Date-Time: 24/11/2026 - 02:09
 ********************************************************************/
#ifndef baseCoreTypes_header_guard_h
#define baseCoreTypes_header_guard_h

#include "base/baseMetagen.h"
#include "base/baseMetagenCommon.gen.h"

global StructTypeMembArray gstr8MembDefsTable;
global StructType gstr8StructInfo;
global TypeInfo gstr8TypeInfo;
global StructTypeMembArray gDateTimeMembDefsTable;
global StructType gDateTimeStructInfo;
global TypeInfo gDateTimeTypeInfo;

typedef union
    {
        u16 i;
        u8 v[2];
        struct
        {
            u8 low;
            u8 high;
        };
    } __anonStructUnion0;

typedef struct
        {
            u8 low;
            u8 high;
        } __anonStructUnion1;
global StructTypeMembArray g__anonStructUnion1MembDefsTable;
global StructType g__anonStructUnion1StructInfo;
global TypeInfo g__anonStructUnion1TypeInfo;
global StructTypeMembArray g__anonStructUnion0MembDefsTable;
global StructType g__anonStructUnion0StructInfo;
global TypeInfo g__anonStructUnion0TypeInfo;
global StructTypeMembArray gU16MembDefsTable;
global StructType gU16StructInfo;
global TypeInfo gU16TypeInfo;

typedef union
    {
        i16 i;
        i8 v[2];
        struct
        {
            i8 low;
            i8 high;
        };
    } __anonStructUnion2;

typedef struct
        {
            i8 low;
            i8 high;
        } __anonStructUnion3;
global StructTypeMembArray g__anonStructUnion3MembDefsTable;
global StructType g__anonStructUnion3StructInfo;
global TypeInfo g__anonStructUnion3TypeInfo;
global StructTypeMembArray g__anonStructUnion2MembDefsTable;
global StructType g__anonStructUnion2StructInfo;
global TypeInfo g__anonStructUnion2TypeInfo;
global StructTypeMembArray gI16MembDefsTable;
global StructType gI16StructInfo;
global TypeInfo gI16TypeInfo;

typedef union
    {
        u32 i;
        u8 v[sizeof(u32)];
    } __anonStructUnion4;
global StructTypeMembArray g__anonStructUnion4MembDefsTable;
global StructType g__anonStructUnion4StructInfo;
global TypeInfo g__anonStructUnion4TypeInfo;
global StructTypeMembArray gU32MembDefsTable;
global StructType gU32StructInfo;
global TypeInfo gU32TypeInfo;

typedef union
    {
        i32 i;
        i8 v[sizeof(i32)];
    } __anonStructUnion5;
global StructTypeMembArray g__anonStructUnion5MembDefsTable;
global StructType g__anonStructUnion5StructInfo;
global TypeInfo g__anonStructUnion5TypeInfo;
global StructTypeMembArray gI32MembDefsTable;
global StructType gI32StructInfo;
global TypeInfo gI32TypeInfo;

typedef union
    {
        u64 i;
        u8 v[sizeof(u64)];
    } __anonStructUnion6;
global StructTypeMembArray g__anonStructUnion6MembDefsTable;
global StructType g__anonStructUnion6StructInfo;
global TypeInfo g__anonStructUnion6TypeInfo;
global StructTypeMembArray gU64MembDefsTable;
global StructType gU64StructInfo;
global TypeInfo gU64TypeInfo;

typedef union
    {
        i64 i;
        i8 v[sizeof(i64)];
    } __anonStructUnion7;
global StructTypeMembArray g__anonStructUnion7MembDefsTable;
global StructType g__anonStructUnion7StructInfo;
global TypeInfo g__anonStructUnion7TypeInfo;
global StructTypeMembArray gI64MembDefsTable;
global StructType gI64StructInfo;
global TypeInfo gI64TypeInfo;


#endif
