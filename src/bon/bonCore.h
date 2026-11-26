#ifndef BON_CORE_H
#define BON_CORE_H

#include "base/baseCore.h"
#include "base/baseStrings.h"
#include "base/baseMemory.h"
#include "base/baseThreads.h"

typedef enum BONValueKind
{
    BON_VALUE_INVALID,
    BON_VALUE_BOOL,
    BON_VALUE_NULL,
    BON_VALUE_OBJ,
    BON_VALUE_ARRAY,
    BON_VALUE_INTEGER,
    BON_VALUE_FLOATING,
    BON_VALUE_STRING,
}BONValueKind;

typedef struct BONValueList 
{ 
    struct BONValueListNode *first; 
    struct BONValueListNode *last; 
    u64 len; 
    u64 totalSize; 
}BONValueList;

typedef struct BONValuePtrList 
{ 
    struct BONValuePtrListNode *first; 
    struct BONValuePtrListNode *last; 
    u64 len; 
    u64 totalSize; 
}BONValuePtrList;

typedef struct BONObjMemb BONObjMemb;
BASE_CREATE_EFFICIENT_LL_DECLS(BONObjMembList, BONObjMemb)

typedef struct BONValue
{
    BONValueKind kind;
    str8 strRep;
    union
    {
        bool asBool;
        BONValueList asArray;
        BONObjMembList asObj;
        f64 asF64;
        i64 asI64;
        str8 asStr8;
    };
}BONValue;

BASE_CREATE_LL_JUST_NODE_DECLS_EX(BONValueList, BONValueListNode, BONValue)
BASE_CREATE_LL_JUST_LIST_FUNC_DECLS_EX(BONValueList, BONValueListNode, BONValue)

BASE_CREATE_LL_JUST_NODE_DECLS_EX(BONValuePtrList, BONValuePtrListNode, BONValue*)
BASE_CREATE_LL_JUST_LIST_FUNC_DECLS_EX(BONValuePtrList, BONValuePtrListNode, BONValue*)

typedef struct BONObjMemb
{
    str8 name;
    BONValue value;

    struct BONObjMemb *next;
    struct BONObjMemb *prev;
}BONObjMemb;

// path can be example: obj.child.subchild.etc
// if its an array, you can do, obj.child.array.9
// or even obj.child.array.12.name.len.1
BONValue *bonFind(BONValue *root, str8 path);

// similar to normal jsonFind, but it can get items from within arrays, eg:
// books.author.names.first
// books is an array, it will get all authors from all books and names is an array in author
// it will get all the first names for all the authors
BONValuePtrList bonFindAll(Arena *arena, BONValue *root, str8 path);

f64 bonFindF64(BONValue *root, str8 path, f64 def);
i64 bonFindI64(BONValue *root, str8 path, i64 def);
str8 bonFindStr8(BONValue *root, str8 path, str8 def);
bool bonFindBool(BONValue *root, str8 path, bool def);

BONValue *bonArrayIndex(BONValue *array, u64 index);
#endif