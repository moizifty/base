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
#define metagen_scope(...)
#define metagen_default(...)
#define metagen_tag(...)
#define metagen_for(...)
#define metagen_defer

#define basePrintStruct(T, S) basePrintStructEx(&(S), (g##T##StructInfo))
#define AnyPushDefault(T, arena)    ((T*)AnyPushDefaultEx(arena, &BASE_TYPEOF(T)).data)
#define defaultof(T, D) (*((T*)AnyDefault(ANY_REF(T, D)).data)) 
#define pushdefaultof(T, arena)    (AnyPushDefault(T, arena))
#define defaultofarray(BASE, D) (*((BASE*)AnyDefault(ANY_ARRAYREF(BASE, D)).data))

#define ANY_COPY(T, S)  ((Any){.data = &(T[1]){(S)}, .info = &g##T##TypeInfo})
#define ANY_REF(T, S)  ((Any){.data = &(S), .info = &g##T##TypeInfo})

#define ANY_ARRAYREFEX(BASE, LEN, DATA)  ((Any){.data = &(DATA), .info = &BASE_TYPEOFARRAY(BASE, LEN)})
#define ANY_ARRAYREF(BASE, DATA)  ((Any){.data = (void*)(DATA), .info = &BASE_TYPEOFARRAY(BASE, BASE_ARRAY_SIZE(DATA))})
#define AS(T, DATA) ((T*)(DATA))

#define BASE_TYPEOF(T)  (g##T##TypeInfo)
#define typeof(T) BASE_TYPEOF(T)

#define BASE_TYPEOFARRAY(BASE, LEN)   ((TypeInfo){.kind = TYPE_ARRAY, .size = (LEN) * (BASE_TYPEOF(BASE).size), .array.base = &BASE_TYPEOF(BASE), .array.size = (LEN)})
#define typeofarray(BASE, LEN) BASE_TYPEOFARRAY(BASE, LEN)

#define SOURCE_HERE (SourceLoc){.line = __LINE__, .file = STR8_LIT_COMP_CONST(__FILE__)}

typedef struct SourceLoc
{
    u64 line;
    str8 file;
    str8 func;
}SourceLoc;

typedef struct IntrospectNote
{
    str8 name;
    str8 value;
}IntrospectNote;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(IntrospectNoteArray, IntrospectNote);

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
    STRUCT_MEMB_EXCLUDE_FLAG = (1 << 1),
    STRUCT_MEMB_EMBEDDEDINUNION_FLAG = (1 << 2),
    STRUCT_MEMB_IGNOREDEFAULT_FLAG = (1 << 3),
}StructTypeMembFlags;

typedef enum StructTypeFlags
{
    STRUCT_MEMBSHAVEDEFAULT_FLAG = (1 << 0),
    STRUCT_MEMBSHAVETAG_FLAG = (1 << 1),
}StructTypeFlags;

typedef struct StructTypeMemb
{
    str8 name;
    str8 rootPath;
    struct TypeInfo *type;

    u64 index;
    u64 size;
    u64 offset;
    u64 rootOffset;
    u64 flags;
    
    str8 tagMemb;
    i64 tagVal;

    str8 def;

    IntrospectNoteArray notes;
}StructTypeMemb;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(StructTypeMembArray, StructTypeMemb)

typedef struct StructTypeMembFindResult
{
    struct StructTypeMemb *memb;
    u64 absoluteOffset;
}StructTypeMembFindResult;

typedef struct StructType
{
    TypeKind typeid;
    
    str8 name;
    StructTypeMembArray *membs;

    u64 flags;
    bool isUnion;

    str8 anonPrefix;
    u64 anonRootOffset;
    struct TypeInfo *root;
    struct TypeInfo *parent;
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
Any AnyDefault(Any anyRef);
Any AnyPushDefaultEx(Arena *arena, TypeInfo *info);
IntrospectNote *StructMembGetNote(StructTypeMemb memb, str8 name);
StructTypeMembFindResult StructFindMemb(TypeInfo *typeInfo, str8 memb);
Any StructGetMembValue(Any structAny, str8 memb);

#include "base/baseMetagenCommon.gen.h"

#endif