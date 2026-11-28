#include "bonParser.h"

void bonParserError(str8 src, char *msg, ...)
{
    baseEPrintf("{r}BON Parser Error: ");

    va_list va;
    va_start(va, msg);

    baseEPrintfV(msg, va);

    va_end(va);


    baseEPrintf("Source: \n");
    baseEPrintf("   | ");
    for (u64 i = 0; i < src.len; i++)
    {
        if (src.data[i] == '\n' || src.data[i] == '\r')
        {
            break;
        }

        basePrintf("{r}%c", src.data[i]);
    }
    baseEPrintf("\n");
}
BONValue bonParserTryParseStringLiteral(str8 bonStr)
{
    BONValue literal = {0};
    if (bonStr.len && bonStr.data[0] == '\"')
    {
        literal.strRep.data = bonStr.data;
        bonStr = Str8Skip(bonStr, 1);

        bool foundEnd = false;
        while(bonStr.len)
        {
            if (bonStr.data[0] == '\\')
            {
                bonStr = Str8Skip(bonStr, 1);

                if (bonStr.len && (bonStr.data[0] == '\"'))
                {
                    bonStr = Str8Skip(bonStr, 1);
                    continue;
                }
            }
            else if (bonStr.data[0] == '\"')
            {
                foundEnd = true;
                break;
            }
            bonStr = Str8Skip(bonStr, 1);
        }

        if (foundEnd)
        {
            literal.kind = BON_VALUE_STRING;
            literal.strRep.len = (u64)(bonStr.data - literal.strRep.data) + 1;
            literal.asStr8 = Str8SubStr8(literal.strRep, 1, literal.strRep.len - 1);
        }
        else
        {
            // error
            return (BONValue){0};
        }
    }


    return literal;
}
BONValue bonParserTryParseLiteral(str8 bonStr)
{
    BONValue literal = {0};

    if (BASE_NULL_OR_EMPTY(bonStr))
    {
        return literal;
    }

    switch (bonStr.data[0])
    {
        case 't':
        case 'f':
        case 'n':
        {
            literal.strRep.data = bonStr.data;
            while (bonStr.len && BASE_ISALPHA(*bonStr.data))
            {
                literal.strRep.len++;
                bonStr = Str8Skip(bonStr, 1);
            }

            if (Str8Equals(literal.strRep, STR8("false"), 0))
            {
                literal.kind = BON_VALUE_BOOL;
                literal.asBool = false;
            }
            else if(Str8Equals(literal.strRep, STR8("true"), 0))
            {
                literal.kind = BON_VALUE_BOOL;
                literal.asBool = true;
            }
            else if(Str8Equals(literal.strRep, STR8("null"), 0))
            {
                literal.kind = BON_VALUE_NULL;
            }
            else
            {
                return (BONValue){0};
            }
        }break;

        case '\"':
        {
            return bonParserTryParseStringLiteral(bonStr);
        }break;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case '-':
        {
            literal.strRep.data = bonStr.data;

            if(bonStr.data[0] == '-')
            {
                literal.strRep.len++;
                bonStr = Str8Skip(bonStr, 1);
            }

            while(bonStr.len && BASE_ISDIGIT(*bonStr.data))
            {
                literal.strRep.len++;
                bonStr = Str8Skip(bonStr, 1);
            }

            bool floating = false;
            if (bonStr.len && bonStr.data[0] == '.')
            {
                floating = true;
                literal.strRep.len++;
                bonStr = Str8Skip(bonStr, 1);

                while(bonStr.len && BASE_ISDIGIT(*bonStr.data))
                {
                    literal.strRep.len++;
                    bonStr = Str8Skip(bonStr, 1);
                }
            }

            if (bonStr.len && (bonStr.data[0] == 'e' || bonStr.data[0] == 'E'))
            {
                floating = true;
                literal.strRep.len++;
                bonStr = Str8Skip(bonStr, 1);

                if (bonStr.len && (bonStr.data[0] == '+' || bonStr.data[0] == '-'))
                {
                    literal.strRep.len++;
                    bonStr = Str8Skip(bonStr, 1);
                }

                while(bonStr.len && BASE_ISDIGIT(*bonStr.data))
                {
                    literal.strRep.len++;
                    bonStr = Str8Skip(bonStr, 1);
                }
            }

            if (floating)
            {
                if (F64TryFromStr8(literal.strRep, &literal.asF64))
                {
                    literal.kind = BON_VALUE_FLOATING;
                }
            }
            else
            {
                if (I64TryFromStr8(literal.strRep, &literal.asI64))
                {
                    literal.kind = BON_VALUE_INTEGER;
                }
            }
        }break;
    }

    return literal;
}
str8 bonParserTryParseIdentifier(str8 bonStr)
{
    str8 ret = {0};
    if (bonStr.len && (BASE_ISALPHA(bonStr.data[0]) || bonStr.data[0] == '_'))
    {
        ret.data = bonStr.data;
        while(BASE_ISALPHA(bonStr.data[0]) || BASE_ISDIGIT(bonStr.data[0]) || bonStr.data[0] == '_')
        {
            ret.len++;
            bonStr = Str8Skip(bonStr, 1);
        }
    }

    return ret;
}
void bonParserSkipWhitespace(str8 *bonStr)
{
    while (bonStr->len && (isspace(*bonStr->data) || bonStr->data[0] == '/'))
    {
        if (bonStr->data[0] == '/')
        {
            if (bonStr->len > 1 && bonStr->data[1] == '/')
            {
                while (bonStr->len && bonStr->data[0] != '\n')
                {
                    *bonStr = Str8Skip(*bonStr, 1);
                }
            }
        }
        else
        {
            *bonStr = Str8Skip(*bonStr, 1);
        }
    }
}
bool bonParserMatchNextNonWhitespaceChar(str8 bonStr, u32 ch)
{
    bonParserSkipWhitespace(&bonStr);
    return bonStr.len && bonStr.data[0] == ch;
}
void bonParserAdvance(str8 *bonStr, u64 amount, bool skipLeadingWhitespace, bool skipTrailingWhitespace)
{
    if (skipLeadingWhitespace)
    {
        bonParserSkipWhitespace(bonStr);
    }

    *bonStr = Str8Skip(*bonStr, amount);

    if (skipTrailingWhitespace)
    {
        bonParserSkipWhitespace(bonStr);
    }
}

BONValue bonParserTryParseObj(Arena *arena, str8 bonStr)
{
    BONValue zeroVal = {0};
    BONValue ret = {0};

    if (bonParserMatchNextNonWhitespaceChar(bonStr, '{'))
    {
        ret.kind = BON_VALUE_OBJ;
        ret.strRep.data = bonStr.data;

        bonParserAdvance(&bonStr, 1, false, false);

        while (bonStr.len && !bonParserMatchNextNonWhitespaceChar(bonStr, '}'))
        {
            bonParserSkipWhitespace(&bonStr);
            
            BONObjMemb *memb = arenaPushType(arena, BONObjMemb);
            str8 membName = bonParserTryParseIdentifier(bonStr);
            if (!BASE_NULL_OR_EMPTY(membName))
            {
                bonParserAdvance(&bonStr, membName.len, false, false);

                memb->name = Str8PushPrintf( arena, "%S", membName);

                if (bonParserMatchNextNonWhitespaceChar(bonStr, ':'))
                {
                    bonParserAdvance(&bonStr, 1, true, true);

                    memb->value = BONValueFromStr8(arena, bonStr);
                    
                    if (memb->value.kind != BON_VALUE_INVALID)
                    {
                        bonParserAdvance(&bonStr, memb->value.strRep.len, true, true);

                        if (bonStr.len && bonStr.data[0] == ',')
                        {
                            bonParserAdvance(&bonStr, 1, false, false);
                        }

                        BONObjMembListPushNodeLast(&ret.asObj, memb);
                    }
                    else
                    {
                        bonParserError(bonStr, "Invalid obj member value\n");
                        return zeroVal;
                    }
                }
                else
                {
                    bonParserError(bonStr, "Expected ':' after obj member name\n");
                    return zeroVal;
                }
            }
            else
            {
                bonParserError(bonStr, "Invalid obj member name\n");
                return zeroVal;
            }
        }

        if (bonParserMatchNextNonWhitespaceChar(bonStr, '}'))
        {
            bonParserAdvance(&bonStr, 1, true, true);
            ret.strRep.len = (u64)(bonStr.data - ret.strRep.data);
        }
        else
        {
            bonParserError(bonStr, "Expected closing '}' for obj value\n");
            return zeroVal;
        }
    }

    return ret;
}

BONValue BONValueFromStr8(Arena *arena, str8 str)
{
    BONValue zeroVal = {0};
    BONValue ret = {0};

    bonParserSkipWhitespace(&str);

    if (BASE_NULL_OR_EMPTY(str))
    {
        return ret;
    }

    switch (str.data[0])
    {
        case '{':
        {
            BONValue val = bonParserTryParseObj(arena, str);
            str = Str8Skip(str, ret.strRep.len);

            return val;
        }break;

        case '[':
        {
            ret.kind = BON_VALUE_ARRAY;
            ret.strRep.data = str.data;
            bonParserAdvance(&str, 1, false, false);

            while (str.len && !bonParserMatchNextNonWhitespaceChar(str, ']'))
            {
                bonParserSkipWhitespace(&str);

                BONValue value = BONValueFromStr8(arena, str);
                if (value.kind != BON_VALUE_INVALID)
                {
                    bonParserAdvance(&str, value.strRep.len, false, true);

                    if (str.len && str.data[0] == ',')
                    {
                        bonParserAdvance(&str, 1, false, false);
                    }

                    BONValueListPushLast(arena, &ret.asArray, value);
                }
                else
                {
                    bonParserError(str, "Invalid array value\n");
                    return zeroVal;
                }

            }

            if (bonParserMatchNextNonWhitespaceChar(str, ']'))
            {
                bonParserAdvance(&str, 1, true, true);
                ret.strRep.len = (u64)(str.data - ret.strRep.data);
            }
            else
            {
                // error
                bonParserError(str, "Expected closing ']' for array value\n");
                return zeroVal;
            }
        }break;

        case 't':
        case 'f':
        case 'n':
        case '\"':
        case '-':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        {
            ret = bonParserTryParseLiteral(str);

            if (ret.kind == BON_VALUE_INVALID)
            {
                bonParserError(str, "Unable to parse literal value.\n");
            }
            else if (str.data[0] == 'f' || str.data[0] == 't')
            {

            }
        }break;

        default:
        {
            bonParserError(str, "Unexpected start of bon value\n");
        }break;
    }

    return ret;
}