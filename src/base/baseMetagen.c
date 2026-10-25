#include "base/baseMetagen.h"
#include "base/baseMetagenCommon.gen.c"

#include "base/baseStrings.h"
#include "base/baseMemory.h"
#include "base/baseThreads.h"

#define TYPE_PRINT_CASE(T, S) case TYPE_##T: {T value = (*(T *)any.data); Str8ListPushLastFmt(temp.arena, &list, S, value); } break

threadlocal u64 gBaseMetagenPtrBaseRecursionCount = 0;
AnyFormatter gDefaultAnyToFormatter = {.derefPtr = {.enabled = false, .maxRecursion = 4}};
AnyFormatter gDefaultAnyFromFormatter = {.derefPtr = {.enabled = false, .maxRecursion = 4}};

bool StructIsListType(TypeInfo *structType)
{
    StructTypeMembFindResult f = StructFindMemb(structType, STR8("first"));
    StructTypeMembFindResult l = StructFindMemb(structType, STR8("last"));
    StructTypeMembFindResult len = StructFindMemb(structType, STR8("len"));

    if (f.memb != null && l.memb != null && len.memb != null)
    {
        if (f.memb->type->kind == TYPE_PTR &&
            l.memb->type->kind == TYPE_PTR &&
            f.memb->type->ptr.base != null &&
            f.memb->type->ptr.base->isStructUnion)
        {
            return true;
        }
    }

    return false;
}
bool I64TryCastFromAny(Any any, i64 *out)
{
    switch (any.info->kind)
    {
        case TYPE_u8:
        {
            *out = (i64)*AS(u8, any.data);
            return true;
        }break;
        case TYPE_u16:
        {
            *out = (i64)*AS(u16, any.data);
            return true;
        }break;
        case TYPE_u32:
        {
            *out = (i64)*AS(u32, any.data);
            return true;
        }break;
        case TYPE_u64:
        {
            *out = (i64)*AS(u64, any.data);
            return true;
        }break;
        case TYPE_i8:
        {
            *out = (i64)*AS(i8, any.data);
            return true;
        }break;
        case TYPE_i16:
        {
            *out = (i64)*AS(i16, any.data);
            return true;
        }break;
        case TYPE_i32:
        {
            *out = (i64)*AS(i32, any.data);
            return true;
        }break;
        case TYPE_i64:
        {
            *out = (i64)*AS(i64, any.data);
            return true;
        }break;
        default:
        {
            if (any.info->isEnum)
            {
                *out = (i64)*AS(i32, any.data);
                return true;
            }

            return false;
        }break;
    }
}
void StructGetAllTags(Arena *arena, Any any, TypeInfo *type, AnyFormatter formatter, Str8List *out)
{
    for(u64 i = 0; i < type->structunion->membs->len; i++)
    {
        StructTypeMemb memb = type->structunion->membs->data[i];

        if (!BASE_NULL_OR_EMPTY(memb.tagMemb))
        {
            Any rootStructAny = {.data = (u8*)any.data - type->structunion->anonRootOffset, .info = type->structunion->root};
            Any tagMembAny = StructGetMembValue(rootStructAny, memb.tagMemb);

            i64 val = 0;
            if (I64TryCastFromAny(tagMembAny, &val))
            {
                if (val == memb.tagVal)
                {
                    if (BASE_NULL_OR_EMPTY(memb.name))
                    {
                        Str8ListPushLastFmt(arena, out, "%S", Str8PushFromAnyEx(arena, (Any){.data = (u8*)any.data + memb.offset, .info = memb.type}, formatter));
                    }
                    else
                    {
                        Str8ListPushLastFmt(arena, out, "%S: %S", memb.name, Str8PushFromAnyEx(arena, (Any){.data = (u8*)any.data + memb.offset, .info = memb.type}, formatter));
                    }
                }
            }
        }
        
        if (memb.type->kind == TYPE_ANONSTRUCTUNION)
        {
            Any membAny = {.data = (u8*)any.data + memb.offset, .info = memb.type};
            StructGetAllTags(arena, membAny, memb.type, formatter, out);
        }
    }
}
str8 Str8PushFromAnyEx(Arena *arena, Any any, AnyFormatter formatter)
{
    Str8List list = {0};

    ArenaTemp temp = baseTempBegin(&arena, 1);

    switch (any.info->kind)
    {
        TYPE_PRINT_CASE(u8, "%u");
        TYPE_PRINT_CASE(u16, "%u");
        TYPE_PRINT_CASE(u32, "%u");
        TYPE_PRINT_CASE(u64, "%llu");
        TYPE_PRINT_CASE(i8, "%d");
        TYPE_PRINT_CASE(i16, "%d");
        TYPE_PRINT_CASE(i32, "%d");
        TYPE_PRINT_CASE(i64, "%lld");
        TYPE_PRINT_CASE(f32, "%f");
        TYPE_PRINT_CASE(f64, "%f");

        case TYPE_bool:
        {
            bool value = *(bool *)any.data;
            Str8ListPushLast(temp.arena, &list, value ? STR8("true") : STR8("false"));
        }break;

        case TYPE_str8:
        {
            if (formatter.disableStrings)
            {
                goto CASE_DEFAULT;
            }
            else
            {
                Str8ListPushLastFmt(temp.arena, &list, "%S", *((str8*)any.data));
            }
        }break;

        case TYPE_ARRAY:
        {
            u64 count = any.info->array.size;

            Str8ListPushLastFmt(temp.arena, &list, "[");
            for (u64 i = 0; i < count; i++)
            {
                Str8ListPushLastFmt(temp.arena, &list, "%S", Str8PushFromAnyEx(temp.arena, (Any){.data = ((u8*)any.data) + i * any.info->array.base->size, .info = any.info->array.base}, formatter));
                
                if (i < count - 1)
                {
                    Str8ListPushLastFmt(temp.arena, &list, ", ");
                }
            }
            Str8ListPushLastFmt(temp.arena, &list, "]");
        }break;

        case TYPE_PTR:
        {
            void *p = *(void **)any.data;
            if (!formatter.derefPtr.enabled|| gBaseMetagenPtrBaseRecursionCount == formatter.derefPtr.maxRecursion || any.info->ptr.base == null || p == null)
            {
                Str8ListPushLastFmt(temp.arena, &list, "%p", p);
            }
            else
            {
                gBaseMetagenPtrBaseRecursionCount++;
                Str8ListPushLastFmt(temp.arena, &list, "%S", Str8PushFromAnyEx(temp.arena, (Any){.info = any.info->ptr.base, .data = p}, formatter));
                gBaseMetagenPtrBaseRecursionCount--;
            }
        }break;

        default:
        {
CASE_DEFAULT:
            if (any.info->isStructUnion && any.info->structunion != null)
            {
                if (any.info->structunion->membs->len)
                {
                    if (StructIsListType(any.info) && formatter.allowList)
                    {
                        Str8ListPushLast(temp.arena, &list, STR8("["));

                        if (any.info->isStructUnion && any.info->structunion != null)
                        {
                            StructTypeMembFindResult firstMemb = StructFindMemb(any.info, STR8("first"));

                            StructTypeMembFindResult nextMemb = StructFindMemb(firstMemb.memb->type->ptr.base, STR8("next"));
                            StructTypeMembFindResult valMemb = StructFindMemb(firstMemb.memb->type->ptr.base, STR8("val"));

                            if (nextMemb.memb != null)
                            {
                                u64 valOffset = 0;
                                TypeInfo *valType = null;
                                if (valMemb.memb != null)
                                {
                                    valOffset = valMemb.absoluteOffset;
                                    valType = valMemb.memb->type;
                                }
                                else
                                {
                                    valOffset = 0;
                                    valType = firstMemb.memb->type->ptr.base;
                                }

                                void *nextData = (void*)((u8*)(*(void**)((u8*)any.data + firstMemb.absoluteOffset)) + nextMemb.absoluteOffset);
                                void *valData = (void*)((u8*)(*(void**)((u8*)any.data + firstMemb.absoluteOffset)) + valOffset);

                                for (; nextData != null; )
                                {
                                    Any a = {.data = valData, .info = valType};
                                    Str8ListPushLast(temp.arena, &list, Str8PushFromAnyEx(temp.arena, a, formatter));

                                    valData = (u8*)(*(void**)(nextData)) + valOffset;
                                    nextData = (u8*)(*(void**)(nextData)) + nextMemb.absoluteOffset;

                                    if (nextData != null)
                                    {
                                        Str8ListPushLast(temp.arena, &list, STR8(", "));
                                    }
                                } 
                            }
                        }
                        else
                        {
                            Str8ListPushLast(temp.arena, &list, STR8("!!!invalidlist!!!"));
                        }

                        Str8ListPushLast(temp.arena, &list, STR8("]"));
                    }
                    else if (any.info->structunion->isUnion && any.info->structunion->flags & STRUCT_MEMBSHAVETAG_FLAG)
                    {
                        Str8List out = {0};
                        StructGetAllTags(temp.arena, any, any.info, formatter, &out);

                        if(out.len > 1)
                        {
                            Str8ListPushLast(temp.arena, &list, STR8("{"));
                        }

                        BASE_LIST_FOREACH(Str8ListNode, node, out)
                        {
                            Str8ListPushLast(temp.arena, &list, node->val);

                            if (node->next != null)
                            {
                                Str8ListPushLast(temp.arena, &list, STR8(", "));
                            }
                        }

                        if(out.len > 1)
                        {
                            Str8ListPushLast(temp.arena, &list, STR8("}"));
                        }
                    }
                    else
                    {
                        if (any.info->kind != TYPE_ANONSTRUCTUNION || any.info->structunion->parent == null)
                        {
                            Str8ListPushLastFmt(temp.arena, &list, "%S{", any.info->structunion->name);
                        }
                        for(u64 i = 0; i < any.info->structunion->membs->len; i++)
                        {
                            StructTypeMemb memb = any.info->structunion->membs->data[i];
                            if (memb.flags & STRUCT_MEMB_IGNOREPRINT_FLAG)
                            {
                                continue;
                            }

                            if (BASE_HAS_FLAG(memb.flags, STRUCT_MEMB_EMBEDDEDINUNION_FLAG) && (memb.type->kind == TYPE_str8 || memb.type->kind == TYPE_PTR))
                            {
                                formatter.derefPtr.enabled = false;
                                formatter.disableStrings = true;
                            }

                            Any a = {.data = memb.offset + (u8*)any.data, .info = memb.type};
                            if (BASE_NULL_OR_EMPTY(memb.name))
                            {
                                Str8ListPushLastFmt(temp.arena, &list, "%S", Str8PushFromAnyEx(temp.arena, a, formatter));
                            }
                            else
                            {
                                
                                str8 anonPrefix = Str8PushFmt(temp.arena, "%S.", any.info->structunion->anonPrefix);
                                str8 displayMembName = memb.name;
                                if (Str8StartsWith(displayMembName, anonPrefix, 0))
                                {
                                    displayMembName = Str8ReplaceStr8(temp.arena, displayMembName, anonPrefix, STR8_EMPTY, 0);
                                }

                                Str8ListPushLastFmt(temp.arena, &list, "%S: ", displayMembName);

                                if (memb.type->kind == TYPE_ANONSTRUCTUNION)
                                {
                                    Str8ListPushLastFmt(temp.arena, &list, "{");
                                }

                                Str8ListPushLastFmt(temp.arena, &list, "%S", Str8PushFromAnyEx(temp.arena, a, formatter));

                                if (memb.type->kind == TYPE_ANONSTRUCTUNION)
                                {
                                    Str8ListPushLastFmt(temp.arena, &list, "}");
                                }
                            }

                            if (i < any.info->structunion->membs->len - 1)
                            {
                                Str8ListPushLastFmt(temp.arena, &list, ", ");
                            }
                        }
                        if (any.info->kind != TYPE_ANONSTRUCTUNION || any.info->structunion->parent == null)
                        {
                            Str8ListPushLastFmt(temp.arena, &list, "}");
                        }
                    }
                }
            }
            else if (any.info->isEnum && any.info->_enum != null)
            {
                i64 value = any.info->size == sizeof(i64) ? *(i64*)any.data : *(i32*)any.data;

                bool found = false;

                if (any.info->_enum->efficient && value >= 0 && value < any.info->_enum->membs->len)
                {
                    EnumTypeMemb memb = any.info->_enum->membs->data[value];
                    Str8ListPushLastFmt(temp.arena, &list, "%S", memb.name);
                    found = true;
                }
                else
                {
                    for(u64 i = 0; i < any.info->_enum->membs->len; i++)
                    {
                        EnumTypeMemb memb = any.info->_enum->membs->data[i];

                        if (memb.value == value)
                        {
                            Str8ListPushLastFmt(temp.arena, &list, "%S", memb.name);
                            found = true;
                            break;

                        }
                    }
                }

                if (!found)
                {
                    Str8ListPushLastFmt(temp.arena, &list, "%lld", value);
                }
            }
            else
            {
                Str8ListPushLastFmt(temp.arena, &list, "!!unhandled any!!");
            }
        }break;
    }

    str8 str = Str8ListJoin(arena, &list, null);
    baseTempEnd(temp);

    return str;
}
str8 Str8PushFromAny(Arena *arena, Any any)
{
    return Str8PushFromAnyEx(arena, any, gDefaultAnyToFormatter);
}

bool AnyTryPushFromStr8Ex(Arena *arena, str8 str, Any *out, AnyFormatter formatter, i64 *len)
{
    *len = 0;
    if (BASE_NULL_OR_EMPTY(str))
    {
        return false;
    }

    str8 origStr = str;
    
    switch (out->info->kind)
    {
        case TYPE_u16:
        {
            *(u16*) out->data = (u16)U64FromStr8Ex(str, len);
        }break;
        case TYPE_u32:
        {
            *(u32*) out->data = (u32)U64FromStr8Ex(str, len);
        }break;
        case TYPE_u64:
        {
            *(u64*) out->data = (u64)U64FromStr8Ex(str, len);
        }break;

        case TYPE_i32:
        {
            *(i32*) out->data = (i32)I64FromStr8Ex(str, len);
        }break;
        case TYPE_i64:
        {
            *(i64*) out->data = I64FromStr8Ex(str, len);
        }break;

        
        case TYPE_f32:
        {
            *(f32*) out->data = (f32)F64FromStr8Ex(str, len);
        }break;
        case TYPE_f64:
        {
            *(f64*) out->data = F64FromStr8Ex(str, len);
        }break;

        case TYPE_bool:
        {
            if (Str8StartsWith(str, STR8("false"), STR_MATCHFLAGS_CASE_INSENSITIVE))
            {
                *len = STR8("false").len;
                *(bool*) out->data = false;
            }
            else if (Str8StartsWith(str, STR8("true"), STR_MATCHFLAGS_CASE_INSENSITIVE))
            {
                *len = STR8("true").len;
                *(bool*) out->data = true;
            }
        }break;

        case TYPE_str8:
        {
            if (str.data[0] == '\"')
            {
                str8 *outStr = (str8 *)out->data;

                str = Str8Skip(str, 1);
                outStr->data = str.data;
                outStr->len = 0;

                while (str.len)
                {
                    if (str.data[0] == '\\' && str.len > 1 && str.data[1] == '\"')
                    {
                        str = Str8Skip(str, 2);
                    }
                    else if (str.data[0] == '\"')
                    {
                        str = Str8Skip(str, 1);
                        break;
                    }
                    else
                    {
                        str = Str8Skip(str, 1);
                    }
                }

                outStr->len = (u64)(str.data - origStr.data) - 2;
                *len = outStr->len + 2;
            }
        }break;

        case TYPE_ARRAY:
        {
            str = Str8TrimStart(str);

            if (str.data[0] == '[')
            {
                str = Str8TrimStart(str);
                str = Str8Skip(str, 1);

                u64 arrayLen = out->info->array.size;

                u64 currLen = 0;
                while (str.len)
                {
                    str = Str8TrimStart(str);
                    if (str.data[0] == ']')
                    {
                        str = Str8Skip(str, 1);
                        str = Str8TrimStart(str);
                        break;
                    }

                    if (currLen < arrayLen)
                    {
                        Any a = {.data = (u8*)out->data + out->info->array.base->size * currLen, .info = out->info->array.base};

                        i64 parsedLen = 0;
                        AnyTryPushFromStr8Ex(arena, str, &a, formatter, &parsedLen);

                        str = Str8Skip(str, parsedLen);
                        str = Str8TrimStart(str);
                        if (str.data[0] == ',')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                        }

                        currLen++;
                    }
                    else
                    {
                        break;
                    }
                }
            }

            *len = (i64)(str.data - origStr.data);
        }break;

        // make sure this case is above default
        case TYPE_Str8List:
        {
            if (formatter.allowList)
            {
                Str8List *outList = (Str8List*) out->data;
                if (str.data[0] == '[')
                {
                    str = Str8Skip(str, 1);

                    while (str.len)
                    {
                        str = Str8TrimStart(str);
                        if (str.data[0] == ']')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                            break;
                        }

                        str8 parsedStr = {0};
                        i64 parsedLen = 0;
                        AnyTryPushFromStr8Ex(null, str, &ANY_REF(str8, parsedStr), gDefaultAnyFromFormatter, &parsedLen);

                        Str8ListPushLast(arena, outList, parsedStr);

                        str = Str8Skip(str, parsedLen);

                        str = Str8TrimStart(str);
                        if (str.data[0] == ',')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                        }
                    }
                }

                break;
            }
            else
            {
                // fallthrough to default, make sure this case is last
            }
        }
        default:
        {
            if (out->info->isStructUnion)
            {
                str = Str8TrimStart(str);
                if (str.data[0] == '{')
                {
                    str = Str8Skip(str, 1);

                    while (str.len)
                    {
                        str = Str8TrimStart(str);

                        if (str.data[0] == '}')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                            break;
                        }

                        str8 iden = Str8ParseIdentifier(str, true);
                        str = Str8Skip(str, iden.len);
                        str = Str8TrimStart(str);

                        Any membAny = StructGetMembValue(*out, iden);

                        while (str.len && (str.data[0] == '[' || str.data[0] == '.'))
                        {
                            if (str.data[0] == '[')
                            {
                                str = Str8Skip(str, 1);
                                if (membAny.info->kind == TYPE_ARRAY)
                                {
                                    i64 parsedLen = 0;
                                    u64 index = U64FromStr8Ex(str, &parsedLen);
                                    str = Str8Skip(str, parsedLen);

                                    if (str.data[0] == ']')
                                    {
                                        str = Str8Skip(str, 1);
                                    }

                                    membAny.data = (u8*)membAny.data + index * membAny.info->array.base->size;
                                    membAny.info = membAny.info->array.base;
                                }
                            }
                            else
                            {
                                str = Str8Skip(str, 1);

                                iden = Str8ParseIdentifier(str, true);
                                str = Str8Skip(str, iden.len);

                                membAny = StructGetMembValue(membAny, iden);
                            }
                        }
                        
                        str = Str8TrimStart(str);
                        if (!BASE_NULL_OR_EMPTY(str) && str.data[0] == '=')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                        }

                        if (!BASE_NULL_OR_EMPTY(str))
                        {
                            i64 membStrLen = 0;
                            AnyTryPushFromStr8Ex(arena, str, &membAny, formatter, &membStrLen);

                            str = Str8Skip(str, membStrLen);
                            str = Str8TrimStart(str);

                            if (!BASE_NULL_OR_EMPTY(str) && str.data[0] == ',')
                            {
                                str = Str8Skip(str, 1);
                                str = Str8TrimStart(str);
                            }
                        }
                    }
                }
                else if (str.data[0] == '[' && formatter.allowList)
                {
                    Any firstMembVal = StructGetMembValue(*out, STR8("first"));
                    Any lastMembVal = StructGetMembValue(*out, STR8("last"));
                    Any lenMembVal = StructGetMembValue(*out, STR8("len"));
                    Any totalSizeMembVal = StructGetMembValue(*out, STR8("totalSize"));

                    TypeInfo *nodeTypeInfo = firstMembVal.info->ptr.base;
                    StructTypeMembFindResult valStructInfo = StructFindMemb(nodeTypeInfo, STR8("val"));
                    TypeInfo *valTypeInfo = null;
                    bool hasValMemb = false;

                    if (valStructInfo.memb == null)
                    {
                        hasValMemb = false;
                        valTypeInfo = nodeTypeInfo;
                    }
                    else
                    {
                        hasValMemb = true;
                        valTypeInfo = valStructInfo.memb->type;
                    }
                    
                    str = Str8Skip(str, 1);

                    Any prevNode = {0};
                    while (str.len)
                    {
                        str = Str8TrimStart(str);
                        if (str.data[0] == ']')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                            break;
                        }

                        Any nodeAny = {0}, valAny = {0};
                        nodeAny.data = arenaPush(arena, nodeTypeInfo->size);
                        nodeAny.info = nodeTypeInfo;

                        valAny.data = (u8*)nodeAny.data + (hasValMemb ? valStructInfo.absoluteOffset : 0);
                        valAny.info = valTypeInfo;

                        i64 parsedLen = 0;
                        AnyTryPushFromStr8Ex(arena, str, &valAny, formatter, &parsedLen);

                        if (*(void**)firstMembVal.data == null)
                        {
                            *(void**)firstMembVal.data = nodeAny.data;
                            *(void**)lastMembVal.data = nodeAny.data;
                        }
                        else
                        {
                            Any nextMembVal = StructGetMembValue(prevNode, STR8("next"));
                            Any prevMembVal = StructGetMembValue(nodeAny, STR8("prev"));

                            *(void**)nextMembVal.data = nodeAny.data;
                            *(void**)prevMembVal.data = prevNode.data;
                        }

                        *(u64*)lenMembVal.data += 1;

                        if (totalSizeMembVal.info != null)
                        {
                            *(u64*)totalSizeMembVal.data += valTypeInfo->size;
                        }

                        str = Str8Skip(str, parsedLen);

                        str = Str8TrimStart(str);
                        if (str.data[0] == ',')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                        }

                        prevNode = nodeAny;
                    }
                }
                *len = (i64)(str.data - origStr.data);
            }
            else if (out->info->isEnum)
            {
                str = Str8TrimStart(str);
                str8 iden = Str8ParseIdentifier(str, false);
                
                bool found = false;
                for (u64 i = 0; i < out->info->_enum->membs->len; i++)
                {
                    EnumTypeMemb memb = out->info->_enum->membs->data[i];
                    if (Str8Equals(iden, memb.name, 0))
                    {
                        *AS(i32, out->data) = memb.value;

                        str = Str8Skip(str, iden.len);
                        *len = origStr.data - str.data;
                        found = true;
                    }
                }

                if (!found)
                {
                    *AS(i32, out->data) = I64FromStr8Ex(str, len);
                }
            }
            else
            {
                baseEPrintf("{r}Unhandled type in AnyFromStr8.\n");
            }
        }break;
    }

    return true;
}

StructTypeMembFindResult StructFindMemb(TypeInfo *typeInfo, str8 memb)
{
    StructTypeMembFindResult ret = {0};

    if (typeInfo->isStructUnion)
    {
        if (typeInfo->structunion != null)
        {
            for(u64 i = 0; i < typeInfo->structunion->membs->len; i++)
            {
                StructTypeMemb membInfo = typeInfo->structunion->membs->data[i];

                if (Str8Equals(membInfo.name, memb, 0))
                {
                    ret.memb = typeInfo->structunion->membs->data + i;
                    ret.absoluteOffset = ret.memb->offset;

                    return ret;
                }
                else if (membInfo.type->kind == TYPE_ANONSTRUCTUNION)
                {
                    if (BASE_NULL_OR_EMPTY(membInfo.name))
                    {
                        ret = StructFindMemb(membInfo.type, memb);
                        if (ret.memb != null)
                        {
                            ret.absoluteOffset += membInfo.offset;
                            return ret;
                        }
                    }
                    else
                    {
                        ArenaTemp temp = baseTempBegin(null, 0);

                        str8 beginsWith = Str8PushFmt(temp.arena, "%S.", membInfo.name);
                        if (Str8StartsWith(memb, beginsWith, 0))
                        {
                            str8 newMemb = Str8PushFmt(temp.arena, "%S.%S", membInfo.type->structunion->anonPrefix, Str8ReplaceStr8(temp.arena, memb, beginsWith, STR8_EMPTY, 0));
                            ret = StructFindMemb(membInfo.type, newMemb);
                            if (ret.memb != null)
                            {
                                ret.absoluteOffset += membInfo.offset;
                                return ret;
                            }
                        }

                        baseTempEnd(temp);
                    }
                }
            }

            if (typeInfo->kind == TYPE_ANONSTRUCTUNION)
            {
                ArenaTemp temp = baseTempBegin(null, 0);
                if(!Str8StartsWith(memb, Str8PushFmt(temp.arena, "%S.", typeInfo->structunion->anonPrefix), 0))
                {
                    str8 newMemb = Str8PushFmt(temp.arena, "%S.%S", typeInfo->structunion->anonPrefix, memb);
                    ret = StructFindMemb(typeInfo, newMemb);
                }
                baseTempEnd(temp);
                return ret;
            }
        }
    }

    return ret;
}

IntrospectNote *StructMembGetNote(StructTypeMemb memb, str8 name)
{
    for(u64 i = 0; i < memb.notes.len; i++)
    {
        if (Str8Equals(memb.notes.data[i].name, name, 0))
        {
            return memb.notes.data + i;
        }
    }

    return null;
}
Any StructGetMembValue(Any structAny, str8 memb)
{
    Any any = {0};
    TypeInfo *structType = structAny.info;

    StructTypeMembFindResult found = StructFindMemb(structAny.info, memb);

    if (found.memb != null)
    {
        any.data = (u8*)structAny.data + found.absoluteOffset;
        any.info = found.memb->type;
    }

    return any;
}

Any AnyDefaultEx(Arena *arena, Any anyRef, AnyFormatter formatter)
{
    switch (anyRef.info->kind)
    {
        case TYPE_u8:
        {
            *AS(u8, anyRef.data) = 0;
        }break;
        case TYPE_u16:
        {
            *AS(u16, anyRef.data) = 0;
        }break;
        case TYPE_u32:
        {
            *AS(u32, anyRef.data) = 0;
        }break;
        case TYPE_u64:
        {
            *AS(u64, anyRef.data) = 0;
        }break;
        case TYPE_i8:
        {
            *AS(i8, anyRef.data) = 0;
        }break;
        case TYPE_i16:
        {
            *AS(i16, anyRef.data) = 0;
        }break;
        case TYPE_i32:
        {
            *AS(i32, anyRef.data) = 0;
        }break;
        case TYPE_i64:
        {
            *AS(i64, anyRef.data) = 0;
        }break;

        case TYPE_f32:
        {
            *AS(f32, anyRef.data) = 0;
        }break;
        case TYPE_f64:
        {
            *AS(f64, anyRef.data) = 0;
        }break;

        case TYPE_bool:
        {
            *AS(bool, anyRef.data) = 0;
        }break;

        case TYPE_str8:
        {
            *AS(str8, anyRef.data) = STR8_EMPTY;
        }break;

        case TYPE_ARRAY:
        {
            if (anyRef.info->array.base->isStructUnion && anyRef.info->array.base->structunion->flags & STRUCT_MEMBSHAVEDEFAULT_FLAG)
            {
                for (u64 i = 0; i <anyRef.info->array.size; i++)
                {
                    Any a = 
                    {
                        .data = AS(u8, anyRef.data) + anyRef.info->array.base->size * i,
                        .info = anyRef.info->array.base,
                    };

                    AnyDefault(a);
                }
            }
            else
            {
                BASE_MEMSET(anyRef.data, 0, anyRef.info->size);
            }
        }break;

        default:
        {
            if (anyRef.info->isStructUnion)
            {
                if (anyRef.info->structunion->flags & STRUCT_MEMBSHAVEDEFAULT_FLAG)
                {
                    StructType *structInfo = anyRef.info->structunion;

                    for (u64 membIndex = 0; membIndex < structInfo->membs->len; membIndex++)
                    {
                        StructTypeMemb memb = structInfo->membs->data[membIndex];

                        Any membAny = {0};
                        if (BASE_NULL_OR_EMPTY(memb.name))
                        {
                            membAny = StructGetMembValue(anyRef, memb.name);
                        }
                        else
                        {
                            membAny.data = (u8*)anyRef.data + memb.offset;
                            membAny.info = memb.type;
                        }

                        if (!BASE_NULL_OR_EMPTY(memb.def))
                        {
                            i64 parsedLen = 0;
                            AnyTryPushFromStr8Ex(arena, memb.def, &membAny, formatter, &parsedLen);

                            BASE_UNUSED_PARAM(parsedLen);

                            if (anyRef.info->structunion->isUnion)
                            {
                                break;
                            }
                        }
                        else if (!BASE_HAS_FLAG(memb.flags, STRUCT_MEMB_IGNOREDEFAULT_FLAG))
                        {
                            AnyDefault(membAny);
                        }
                    }
                }
                else
                {
                    BASE_MEMSET(anyRef.data, 0, anyRef.info->size);
                }
            }
            else
            {
                baseEPrintf("{r}Unhandled type in AnyDefault\n");
            }
        }break;
    }

    return anyRef;
}

Any AnyDefault(Any anyRef)
{
    return AnyDefaultEx(null, anyRef, gDefaultAnyFromFormatter);
}

Any AnyPushDefaultEx(Arena *arena, TypeInfo *info)
{
    void *val = arenaPush(arena, info->size);

    Any any = {.data = val, .info = info};

    AnyFormatter savedFrom = gDefaultAnyFromFormatter, savedTo = gDefaultAnyToFormatter;
    gDefaultAnyFromFormatter.allowList = true;
    gDefaultAnyToFormatter.allowList = true;

    AnyDefaultEx(arena, any, gDefaultAnyFromFormatter);

    gDefaultAnyFromFormatter = savedFrom;
    gDefaultAnyToFormatter = savedTo;
    
    return any;
}
#undef TYPE_PRINT_CASE