#include "bonCore.h"

BASE_CREATE_EFFICIENT_LL_DEFS(BONObjMembList, BONObjMemb)
BASE_CREATE_LL_JUST_NODE_DEFS_EX(BONValueList, BONValueListNode, BONValue)
BASE_CREATE_LL_JUST_LIST_DEFS_EX(BONValueList, BONValueListNode, BONValue)

BASE_CREATE_LL_JUST_NODE_DEFS_EX(BONValuePtrList, BONValuePtrListNode, BONValue*)
BASE_CREATE_LL_JUST_LIST_DEFS_EX(BONValuePtrList, BONValuePtrListNode, BONValue*)

BONValue *bonFind(BONValue *root, str8 path)
{
    ArenaTemp temp = baseTempBegin(null, 0);
    {
        Str8List pathSplit = Str8Split(temp.arena, path, STR8("."), 0, STR_SPLITFLAGS_DISCARD_EMPTY);

        BASE_LIST_FOREACH(Str8ListNode, pathNode, pathSplit)
        {
            u64 subscript = 0;
            if (U64TryFromStr8(pathNode->val, &subscript) && root->kind == BON_VALUE_ARRAY)
            {
                if (subscript < root->asArray.len)
                {
                    u64 i = 0;
                    BASE_LIST_FOREACH_INDEX(BONValueListNode, valNode, root->asArray, i)
                    {
                        if (i == subscript)
                        {
                            root = &valNode->val;
                            break;
                        }
                    }
                }
                else
                {
                    baseTempEnd(temp);
                    return null;
                }
            }
            else if (root->kind == BON_VALUE_OBJ)
            {
                bool found = false;
                
                BASE_LIST_FOREACH(BONObjMemb, memb, root->asObj)
                {
                    if (Str8Equals(memb->name, pathNode->val, 0))
                    {
                        root = &memb->value;
                        found = true;
                        break;
                    }
                }

                if (!found)
                {
                    baseTempEnd(temp);
                    return null;
                }
            }
            else
            {
                baseTempEnd(temp);
                return null;
            }
        }
    }

    baseTempEnd(temp);

    return root;
}

BONValuePtrList bonFindAll(Arena *arena, BONValue *root, str8 path)
{
    BONValuePtrList ret = {0};
    
    BONValue *regularFind = bonFind(root, path);
    if (regularFind != null)
    {
        BONValuePtrListPushLast(arena, &ret, regularFind);
    }
    else
    {
        ArenaTemp temp = baseTempBegin(&arena, 1);
        {
            Str8List pathSplit = Str8Split(temp.arena, path, STR8("."), 0, STR_SPLITFLAGS_DISCARD_EMPTY);

            BASE_LIST_FOREACH(Str8ListNode, pathNode, pathSplit)
            {
                u64 subscript = 0;
                if (U64TryFromStr8(pathNode->val, &subscript) && root->kind == BON_VALUE_ARRAY)
                {
                    if (subscript < root->asArray.len)
                    {
                        u64 i = 0;
                        BASE_LIST_FOREACH_INDEX(BONValueListNode, valNode, root->asArray, i)
                        {
                            if (i == subscript)
                            {
                                root = &valNode->val;
                                break;
                            }
                        }
                    }
                    else
                    {
                        baseTempEnd(temp);
                        return ret;
                    }
                }
                else if (root->kind == BON_VALUE_ARRAY)
                {
                    BASE_LIST_FOREACH(BONValueListNode, valNode, root->asArray)
                    {
                        str8 remainingJoined = Str8ListNodeJoin(temp.arena, pathNode, &(Str8ListJoinParams){.sep = STR8(".")});

                        BONValuePtrList f = bonFindAll(temp.arena, &valNode->val, remainingJoined);

                        BASE_LIST_FOREACH(BONValuePtrListNode, foundVal, f)
                        {
                            BONValuePtrListPushLast(arena, &ret, foundVal->val);
                        }
                    }
                }
                else if (root->kind == BON_VALUE_OBJ)
                {
                    bool found = false;
                    
                    BASE_LIST_FOREACH(BONObjMemb, memb, root->asObj)
                    {
                        if (Str8Equals(memb->name, pathNode->val, 0))
                        {
                            root = &memb->value;
                            found = true;
                            break;
                        }
                    }

                    if (!found)
                    {
                        baseTempEnd(temp);
                        return ret;
                    }
                }
                else
                {
                    baseTempEnd(temp);
                    return ret;
                }
            }
        }

        baseTempEnd(temp);
    }

    return ret;
}

f64 bonFindF64(BONValue *root, str8 path, f64 def)
{
    BONValue *val = bonFind(root, path);

    if (val != null && val->kind == BON_VALUE_FLOATING)
    {
        return val->asF64;
    }

    return def;
}
i64 bonFindI64(BONValue *root, str8 path, i64 def)
{
    BONValue *val = bonFind(root, path);

    if (val != null && val->kind == BON_VALUE_INTEGER)
    {
        return val->asI64;
    }

    return def;
}

str8 bonFindStr8(BONValue *root, str8 path, str8 def)
{
    BONValue *val = bonFind(root, path);

    if (val != null && val->kind == BON_VALUE_STRING)
    {
        return val->asStr8;
    }

    return def;
}

bool bonFindBool(BONValue *root, str8 path, bool def)
{
    BONValue *val = bonFind(root, path);

    if (val != null && val->kind == BON_VALUE_BOOL)
    {
        return val->asBool;
    }

    return def;
}

BONValue *jsonArrayIndex(BONValue *array, u64 index)
{
    if (array->kind == BON_VALUE_ARRAY && index < array->asArray.len)
    {
        u64 i = 0;
        BASE_LIST_FOREACH_INDEX(BONValueListNode, val, array->asArray, i)
        {
            if (i == index)
            {
                return &val->val;
            }
        }
    }

    return null;
}