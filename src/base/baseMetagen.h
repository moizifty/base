#ifndef BASE_METAGEN_H
#define BASE_METAGEN_H

#include "base/baseCore.h"

// metagen commands
#define metagen_gentable(...)
#define metagen_introspect(...)
#define metagen_introspectexclude(...)
#define metagen_introspectnote(...)
#define metagen_genprintstructmemb(...)
#define metagen_embedfile(name, path, mode)
#define metagen_lambda(...)
#define metagen_defer

#define basePrintStruct(T, S) basePrintStructEx(&(S), (g##T##StructInfo))
#define ANY(T, S)  ((Any){.data = &(S), .info = g##T##StructInfo})

typedef enum TypeKind
{
    TYPE_u8 = 0,
    TYPE_u16,
    TYPE_u32,
    TYPE_u64,
    TYPE_i8,
    TYPE_i16,
    TYPE_i32,
    TYPE_i64,
    TYPE_f32,
    TYPE_f64,
    TYPE_str8,
    TYPE_Str8List,
    TYPE_str16,
    TYPE_bool,
    TYPE_void,
    TYPE_CUSTOM_BEGIN
}TypeKind;

typedef struct StructTypeMemb
{
    str8 name;
    TypeKind type;

    u64 size;
    u64 offset;
    u64 isPointer : 1;
    u64 isArray : 1;

    u64 arrayLen;
    str8 note;
}StructTypeMemb;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(StructTypeMembArray, StructTypeMemb)

typedef struct StructType
{
    str8 name;
    TypeKind typeid;

    u64 size;
    u64 align;
    StructTypeMembArray *membs;
}StructType;

typedef struct Any
{
    void *data;
    StructType info;
}Any;

typedef struct Str8List Str8List;
str8 Str8PushFromAny(Arena *arena, Any any);
#include "base/baseMetagenCommon.gen.h"

#endif