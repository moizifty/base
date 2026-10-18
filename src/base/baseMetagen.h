#ifndef BASE_METAGEN_H
#define BASE_METAGEN_H

#include "base/baseCore.h"

// metagen commands
#define metagen_introspect(...)
#define metagen_introspectexclude(...)
#define metagen_introspectptrbase(...)
#define metagen_introspectignoreprint(...)
#define metagen_introspectnote(...)
#define metagen_embedfile(name, path, mode)
#define metagen_lambda(...)
#define metagen_defer

#define basePrintStruct(T, S) basePrintStructEx(&(S), (g##T##StructInfo))
#define ANY_COPY(T, S)  ((Any){.data = &(T[1]){(S)}, .info = &g##T##TypeInfo})
#define ANY_REF(T, S)  ((Any){.data = &(S), .info = &g##T##TypeInfo})
#define BASE_TYPEOF(T)  (g##T##TypeInfo)

typedef enum TypeKind
{
    TYPE_ARRAY,
    TYPE_PTR,
    TYPE_ANONSTRUCTUNION,
    TYPE_CUSTOM_BEGIN
}TypeKind;

typedef enum StructTypeMembFlags
{
    STRUCT_MEMB_IGNOREPRINT_FLAG = (1 << 0),
}StructTypeMembFlags;

typedef struct StructTypeMemb
{
    str8 name;
    struct TypeInfo *type;

    u64 index;
    u64 size;
    u64 offset;
    str8 note;
    u64 flags;

    bool embeddedInUnion;
}StructTypeMemb;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(StructTypeMembArray, StructTypeMemb)

typedef struct StructType
{
    TypeKind typeid;
    
    str8 name;
    StructTypeMembArray *membs;

    bool isUnion;
}StructType;

typedef struct EnumTypeMemb
{
    str8 name;
    i64 value;
    u64 index;
}EnumTypeMemb;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(EnumTypeMembArray, EnumTypeMemb)

typedef struct EnumType
{
    TypeKind typeid;
    
    str8 name;
    EnumTypeMembArray *membs;

    bool efficient;
}EnumType;

typedef struct TypeInfo
{
    TypeKind kind;
    union
    {
        StructType *structunion;
        EnumType *_enum;
        struct
        {
            struct TypeInfo *base;
            u64 size;
        }array;

        struct
        {
            struct TypeInfo *base;
        }ptr;
    };

    bool isStructUnion;
    bool isEnum;

    u64 size;
    u64 align;
}TypeInfo;

typedef struct Any
{
    void *data;
    TypeInfo *info;
}Any;

typedef struct Str8List Str8List;

typedef struct AnyFormatter
{
    struct
    {
        bool enabled;
        u64 maxRecursion;
    }derefPtr;

    bool allowList;
    bool disableStrings;
}AnyFormatter;

global AnyFormatter gDefaultAnyToFormatter;
global AnyFormatter gDefaultAnyFromFormatter;

str8 Str8PushFromAnyEx(Arena *arena, Any any, AnyFormatter formatter);
str8 Str8PushFromAny(Arena *arena, Any any);
bool AnyTryPushFromStr8Ex(Arena *arena, str8 str, Any *out, AnyFormatter formatter, i64 *len);

StructTypeMemb *StructFindMemb(TypeInfo typeInfo, str8 memb);
Any StructGetMembValue(Any structAny, str8 memb);

#include "base/baseMetagenCommon.gen.h"

#endif