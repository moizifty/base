#include "base/baseMetagen.h"
#include "base/baseMetagenCommon.gen.c"

#include "base/baseStrings.h"
#include "base/baseMemory.h"

#define TYPE_PRINT_CASE(T, S) case TYPE_##T: {T value = (*(T *)any.data); Str8ListPushLastFmt(temp.arena, &list, S, value); } break

threadlocal u64 gBaseMetagenPtrBaseRecursionCount = 0;
AnyFormatter gDefaultAnyToFormatter = {.derefPtr = {.enabled = false, .maxRecursion = 4}};
AnyFormatter gDefaultAnyFromFormatter = {.derefPtr = {.enabled = false, .maxRecursion = 4}};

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
                Str8ListPushLastFmt(temp.arena, &list, "%S{", any.info->structunion->name);
                for(u64 i = 0; i < any.info->structunion->membs->len; i++)
                {
                    StructTypeMemb memb = any.info->structunion->membs->data[i];
                    if (memb.flags & STRUCT_MEMB_IGNOREPRINT_FLAG)
                    {
                        continue;
                    }

                    if (memb.embeddedInUnion && (memb.type->kind == TYPE_str8 || memb.type->kind == TYPE_PTR))
                    {
                        formatter.derefPtr.enabled = false;
                        formatter.disableStrings = true;
                    }

                    Str8ListPushLastFmt(temp.arena, &list, "%S: %S", memb.name, Str8PushFromAnyEx(temp.arena, (Any){.data = memb.offset + (u8*)any.data, .info = memb.type}, formatter));
                    
                    if (i < any.info->structunion->membs->len - 1)
                    {
                        Str8ListPushLastFmt(temp.arena, &list, ", ");
                    }
                }
                Str8ListPushLastFmt(temp.arena, &list, "}");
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

                    u64 nextMembIndex = 0;
                    while (str.len)
                    {
                        str = Str8TrimStart(str);

                        if (str.data[0] == '}')
                        {
                            str = Str8Skip(str, 1);
                            str = Str8TrimStart(str);
                            break;
                        }

                        str8 iden = Str8ParseIdentifier(str);
                        StructTypeMemb *membInfo = null;
                        Any membAny = {0};

                        if (!BASE_NULL_OR_EMPTY(iden))
                        {
                            membInfo = StructFindMemb(*out->info, iden);
                            membAny = StructGetMembValue(*out, iden);
                            nextMembIndex = membInfo->index == out->info->structunion->membs->len - 1 ? out->info->structunion->membs->len - 1 : membInfo->index + 1;
                            
                            str = Str8Skip(str, iden.len);
                            str = Str8TrimStart(str);

                            if (!BASE_NULL_OR_EMPTY(str) && str.data[0] == '=')
                            {
                                str = Str8Skip(str, 1);
                                str = Str8TrimStart(str);
                            }
                        }
                        else
                        {
                            membInfo = out->info->structunion->membs->data + nextMembIndex;
                            membAny.data = (u8*)out->data + membInfo->offset;
                            membAny.info = membInfo->type;
                            nextMembIndex += 1;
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
                    StructTypeMemb *valStructInfo = StructFindMemb(*nodeTypeInfo, STR8("val"));
                    TypeInfo *valTypeInfo = null;
                    bool hasValMemb = false;

                    if (valStructInfo == null)
                    {
                        hasValMemb = false;
                        valTypeInfo = nodeTypeInfo;
                    }
                    else
                    {
                        hasValMemb = true;
                        valTypeInfo = valStructInfo->type;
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

                        valAny.data = (u8*)nodeAny.data + (hasValMemb ? valStructInfo->offset : 0);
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
        }break;
    }

    return true;
}

StructTypeMemb *StructFindMemb(TypeInfo typeInfo, str8 memb)
{
    if (typeInfo.isStructUnion)
    {
        if (typeInfo.structunion != null)
        {
            for(u64 i = 0; i < typeInfo.structunion->membs->len; i++)
            {
                if (Str8Equals(typeInfo.structunion->membs->data[i].name, memb, 0))
                {
                    return typeInfo.structunion->membs->data + i;
                }
            }
        }
    }

    return null;
}

Any StructGetMembValue(Any structAny, str8 memb)
{
    Any any = {0};

    StructTypeMemb *membInfo = StructFindMemb(*structAny.info, memb);

    if (membInfo != null)
    {
        any.data = (u8*)structAny.data + membInfo->offset;
        any.info = membInfo->type;
    }

    return any;
}

#undef TYPE_PRINT_CASE