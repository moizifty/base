#include "base/baseCoreTypes.h"
#include "baseCore.h"
#include "baseMemory.h"
#include "baseStrings.h"
#include "baseThreads.h"
#include <string.h>

#include "baseStrings.gen.c"

BASE_CREATE_LL_DEFS(U16List, u16)
BASE_CREATE_LL_DEFS(U8List, u8)
BASE_CREATE_EFFICIENT_LL_DEFS(StrFmtSpecList, StrFmtSpec)

StrFmtSpecTableEntry gStrSpecs[] = 
{
    {
        .name = STR8_LIT_COMP_CONST("i32"),
        .kind = STR_FMT_SPEC_I32,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("f32"),
        .kind = STR_FMT_SPEC_F32,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("bool"),
        .kind = STR_FMT_SPEC_BOOL,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("str8"),
        .kind = STR_FMT_SPEC_STR8,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("any"),
        .kind = STR_FMT_SPEC_ANY,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
            {
                .name = STR8_LIT_COMP_CONST("allowlist"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.allowList),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("list"),
        .kind = STR_FMT_SPEC_LIST,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("iden"),
        .kind = STR_FMT_SPEC_IDEN,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },
        }
    },

    {
        .name = STR8_LIT_COMP_CONST("decons"),
        .kind = STR_FMT_SPEC_DECONSTRUCT,
        .params = 
        {
            {
                .name = STR8_LIT_COMP_CONST("throw"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.throwAway),
                .hasValue = false
            },

            {
                .name = STR8_LIT_COMP_CONST("sep"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.decons.sep),
                .hasValue = true
            },
            {
                .name = STR8_LIT_COMP_CONST("names"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.decons.showNames),
                .hasValue = false
            },
            {
                .name = STR8_LIT_COMP_CONST("deref"),
                .offset = BASE_OFFSETOF(StrFmtSpec, info.decons.shouldDeref),
                .hasValue = false
            },
        },
    },
};

Str8ListNode *Str8ListFirst(Str8List *l, Str8ListFirstFunc func)
{
	BASE_PTR_LIST_FOREACH(Str8ListNode, node, l)
	{
		if (func(node))
		{
			return node;
		}
	}
	return null;
}
Str8List Str8ListWhereList(Arena *arena, Str8List *l, Str8ListWhereFunc func)
{
	Str8List ret = {0};
    BASE_PTR_LIST_FOREACH(Str8ListNode, node, l)
    {
        if (func(node))
        {
            Str8ListPushLast(arena, &ret, node->val);
        }
    }
    return ret;
}
void Str8ListPushNodeLast(Str8List *l, Str8ListNode *node)
{
	BasePtrListNodePushLast(l, node);
	l->totalSize += sizeof(node->val);
	l->totalBytes += node->val.len;
}
void Str8ListPushNodeFirst(Str8List *l, Str8ListNode *node)
{
	BasePtrListNodePushFirst(l, node);
	l->totalSize += sizeof(node->val);
	l->totalBytes += node->val.len;
}
void Str8ListInsertNode(Str8List *l, Str8ListNode *prev, Str8ListNode *node)
{
	BaseDllNodeInsert(l->first, l->last, prev, node);
	l->len += 1;
	l->totalSize += sizeof(node->val);
	l->totalBytes += node->val.len;
}
void Str8ListPushLast(Arena *arena, Str8List *l, str8 value)
{
	Str8ListNode *n = arenaPush(arena, sizeof(Str8ListNode));
	n->val = value;
	Str8ListPushNodeLast(l, n);
}
void Str8ListPushFirst(Arena *arena, Str8List *l, str8 value)
{
	Str8ListNode *n = arenaPush(arena, sizeof(Str8ListNode));
	n->val = value;
	Str8ListPushNodeFirst(l, n);
}
void Str8ListPushInsert(Arena *arena, Str8List *l, Str8ListNode *prev, str8 value)
{
	Str8ListNode *n = arenaPush(arena, sizeof(Str8ListNode));
	n->val = value;
	Str8ListInsertNode(l, prev, n);
}

void Str8ListPopNodeLast(Str8List *l)
{
    if (BASE_ANY_PTR(l))
    {
        l->totalBytes -= l->last->val.len;
        l->totalSize -= sizeof(l->last->val);
	    BasePtrListNodeRemove(l, l->last);
    }
}

void Str8ListPushLastPrintf( Arena *arena, Str8List *l, const char *fmt, ...)
{
    va_list list;
    va_start(list, fmt);

    str8 s = Str8PushFmtV(arena, fmt, list);

    va_end(list);

    Str8ListPushLast(arena, l, s);
}

void Str8ListPushListLast(Arena *arena, Str8List *l, Str8List* a)
{
    BASE_PTR_LIST_FOREACH(Str8ListNode, n, a)
    {
        Str8ListPushLast(arena, l, n->val);
    }
}

u64 Str8ListFindFirst(Str8List *l, str8 needle, StrMatchFlags flags)
{
    u64 index = 0;
    BASE_PTR_LIST_FOREACH_INDEX(Str8ListNode, node, l, index)
    {
        if (Str8Equals(node->val, needle, flags))
        {
            break;
        }
    }

    return index;
}
str8 Str8ListJoin(Arena *arena, Str8List *l, Str8ListJoinParams *optionals)
{
    Str8ListJoinParams params = {0};
    if (optionals != null)
    {
        params = *optionals;
    }

    u64 sepCount = (l->len > 0) ? l->len - 1 : 0;
    u64 resultTotalSize = (params.pre.len + l->totalBytes + (sepCount * params.sep.len) + params.post.len);

    str8 result = {0};
    result.data = arenaPushNoZero(arena, resultTotalSize + 1);
    result.len = resultTotalSize;

    u8 *destPtr = result.data;
    BASE_MEMCPY(destPtr, params.pre.data, params.pre.len);

    destPtr += params.pre.len;
    
    BASE_PTR_LIST_FOREACH(Str8ListNode, node, l)
    {
        BASE_MEMCPY(destPtr, node->val.data, node->val.len);

        destPtr += node->val.len;
        if (node != l->last)
        {
            BASE_MEMCPY(destPtr, params.sep.data, params.sep.len);
            destPtr += params.sep.len;
        }
    }

    BASE_MEMCPY(destPtr, params.post.data, params.post.len);
    destPtr += params.post.len;

    *destPtr = '\0';

    return result;
}
str8 Str8ListNodeJoin(Arena *arena, Str8ListNode *node, Str8ListJoinParams *optionals)
{
    Str8List list = {0};
    list.first = node;
    list.last = node;

    while (list.last)
    {
        list.totalBytes += list.last->val.len;
        list.len += 1;
        list.last = list.last->next;
    }

    return Str8ListJoin(arena, &list, optionals);
}
Str8Array Str8ListFlattenToArray(Arena *arena, Str8List *l)
{
    Str8Array view = {0};
	view.data = arenaPushNoZero(arena, l->totalSize);
	view.len = l->len;
	i64 i = 0;
	BASE_PTR_LIST_FOREACH(Str8ListNode, node, l)
	{
		str8 *elem = view.data;
		elem[i] = node->val;
		i++;
	}
	return view;
}

str8 baseStr8(u8 *bytes, u64 size)
{
    return (str8) {.data = bytes, .len = size};
}
str16 baseStr16(u16 *bytes, u64 size)
{
    return (str16) {.data = bytes, .len = size};
}
str32 baseStr32(u32 *bytes, u64 size)
{
    return (str32) {.data = bytes, .len = size};
}

u64 baseStr16DataLen(u16 *str)
{
    u64 i = 0;
    for(; str[i] != '\0'; i++);
    return i;
}

str8 Str8PushCopy(Arena *arena, str8 str)
{
    str8 s = {0};
    s.data = arenaPushNoZero(arena, str.len + 1);
    s.len = str.len;

    BASE_MEMCPY(s.data, str.data, s.len);
    s.data[s.len] = '\0';

    return s;
}
str8 Str8PushFmtV(Arena *arena, const char *fmt, va_list args)
{
    // you cannot reuse va_list after its been passed into a function
    va_list list, list2;
    va_copy(list, args);
    va_copy(list2, args);

    i64 numWritten = stbsp_vsnprintf(null, 0, (char *)fmt, list);

    str8 s = {0};
    s.data = arenaPushNoZero(arena, numWritten + 1);
    s.len = numWritten;

    stbsp_vsnprintf((char *)s.data, (int)s.len + 1, (char *)fmt, list2);
    return s;
}
str8 Str8PushPrintf( Arena *arena, const char* fmt, ...)
{
    va_list list;
    va_start(list, fmt);

    str8 s = Str8PushFmtV(arena, fmt, list);

    va_end(list);
    return s;
}

bool Str8IsNullOrEmpty(str8 a)
{
    return a.data == null || a.len <= 0;
}
i64 Str8Compare(str8 a, str8 b)
{
    if (a.data == null || b.data == null)
    {
        if (a.len == b.len)
        {
            return 0;
        }
        else return INT64_MAX;
    }

    return strcmp((char *)a.data, (char *) b.data);
}

bool Str8Equals(str8 a, str8 b, StrMatchFlags flags)
{
    bool result = false;
    if (a.len == b.len)
    {
        result = true;
        for(u64 i = 0; i < a.len; i++)
        {
            bool match = a.data[i] == b.data[i];
            if (flags & STR_MATCHFLAGS_CASE_INSENSITIVE)
            {
                match = (toupper(a.data[i]) == toupper(b.data[i]));
            }

            if (flags & STR_MATCHFLAGS_SLASH_INSENSITIVE)
            {
                match = ((a.data[i] == '\\' ? '/' : a.data[i])) == ((b.data[i] == '\\' ? '/' : b.data[i]));
            }

            if(!match)
            {
                return false;
            }
        }
    }

    return result;
}
bool Str8Contains(str8 a, str8 needle, StrMatchFlags flags)
{
    return Str8FindSubStr8(a, needle, 0, flags) != a.len;
}
str8 Str8SubStr8(str8 str, u64 start, u64 end)
{
    u64 min = start;
    u64 max = end;
    if(max > str.len)
    {
        max = str.len;
    }

    if(min > str.len)
    {
        min = str.len;
    }
    if(min > max)
    {
        u64 swap = min;
        min = max;
        max = swap;
    }
    str.len = max - min;
    str.data += min;
    
    return str;
}
u64 Str8FindSubStr8(str8 haystack, str8 needle, u64 startPos, StrMatchFlags flags)
{
    u64 foundIndex = haystack.len;
    for(u64 i = startPos; i < haystack.len; i += 1)
    {
        if(i + needle.len <= haystack.len)
        {
            str8 substr = Str8SubStr8(haystack, i, i + needle.len);
            if(Str8Equals(substr, needle, flags))
            {
                foundIndex = i;
                if(!(flags & STR_MATCHFLAGS_FIND_LAST))
                {
                    break;
                }
            }
        }
    }
    return foundIndex;
}
str8 Str8Replace(Arena *arena, str8 str, u8 old, u8 new)
{
    str8 ret = Str8PushPrintf( arena, "%S", str);

    for(u64 i = 0; i < ret.len; i++)
    {
        if(ret.data[i] == old)
        {
            ret.data[i] = new;
        }
    }

    return ret;
}
str8 Str8ReplaceStr8(Arena *arena, str8 str, str8 old, str8 new, StrMatchFlags flags)
{
    u64 foundIndex = Str8FindSubStr8(str, old, 0, flags);

    if (str.len < old.len || foundIndex == str.len)
    {
        return Str8PushPrintf( arena, "%S", str);
    }

    u64 newLen = str.len + (new.len - old.len);
    u8 *data = arenaPushArray(arena, u8, newLen);

    str8 preStr = foundIndex > 0 ? Str8SubStr8(str, 0, foundIndex) : STR8_EMPTY;
    str8 postStr = foundIndex + old.len < str.len ? Str8SubStr8(str, foundIndex + old.len, str.len) : STR8_EMPTY;

    str8 ret = Str8PushPrintf( arena, "%S%S%S", preStr, new, postStr);

    return ret;
}
str8 Str8ReplaceAll(Arena *arena, str8 str, str8 old, str8 new, StrMatchFlags flags)
{
    ArenaTemp temp = baseTempBegin(&arena, 1);

    Str8List split = Str8Split(temp.arena, str, old, flags, 0);

    str8 ret = Str8ListJoin(arena, &split, &(Str8ListJoinParams){.sep = new});

    baseTempEnd(temp);
    return ret;
}
bool Str8StartsWith(str8 str, str8 startsWith, StrMatchFlags flags)
{
    if(str.len < startsWith.len)
    {
        return false;
    }

    str8 a = {.data = str.data, .len = startsWith.len};

    return Str8Equals(a, startsWith, flags);
}
bool Str8EndsWith(str8 str, str8 endsWith, StrMatchFlags flags)
{
    if(str.len < endsWith.len)
    {
        return false;
    }

    str8 a = {.data = (str.data + str.len) - endsWith.len, .len = endsWith.len};

    return Str8Equals(a, endsWith, flags);
}
str8 Str8Skip(str8 str, i64 amount)
{
    str8 a = str;

    if (!BASE_NULL_OR_EMPTY(a))
    {
        if ((i64)a.len >= amount)
        {
            a.data += amount;
            a.len -= amount;
        }
        else
        {
            a.data += str.len;
            a.len -= str.len;
        }
    }

    return a;
}
Str8List Str8Split(Arena *arena, str8 str, str8 splitWith, StrMatchFlags matchFlags, StrSplitFlags splitFlags)
{
    Str8List ret = {0};

    u64 lastIndex = 0;
    str8 remainingStr = str;

    bool noCopy = splitFlags & STR_SPLITFLAGS_NO_COPY;
    while(lastIndex < remainingStr.len)
    {
        u64 swIndex = Str8FindSubStr8(remainingStr, splitWith, 0, matchFlags);
        if (swIndex == remainingStr.len)
        {
            break;
        }

        str8 before =
        {
            .data = remainingStr.data,
            .len = swIndex,
        };

        if (BASE_ANY(before) || !(splitFlags & STR_SPLITFLAGS_DISCARD_EMPTY))
        {
            Str8ListPushLast(arena, &ret, (noCopy) ? before : Str8PushCopy(arena, before));
        }


        remainingStr.data += swIndex + splitWith.len;
        remainingStr.len -= (splitWith.len + swIndex);
    }

    if (BASE_ANY(remainingStr) || !(splitFlags & STR_SPLITFLAGS_DISCARD_EMPTY))
    {
        Str8ListPushLast(arena, &ret, (noCopy) ? remainingStr : Str8PushCopy(arena, remainingStr));

    }
    
    return ret;
}
str8 Str8TrimStart(str8 str)
{
    str8 a = str;
    if (!BASE_NULL_OR_EMPTY(a))
    {
        while ((a.len > 0) && (a.data[0] == ' ' || a.data[0] == '\t' || a.data[0] == '\r' || a.data[0] == '\n' || a.data[0] == '\f'))
        {
            a.data++;
            a.len--;
        }
    }

    return a;
}
str8 Str8TrimEnd(str8 str)
{
    str8 a = str;
    if (!BASE_NULL_OR_EMPTY(a))
    {
        while ((a.len > 0) && (a.data[a.len - 1] == ' ' || a.data[a.len - 1] == '\t' || a.data[a.len - 1] == '\r' || a.data[a.len - 1] == '\n' || a.data[a.len - 1] == '\f'))
        {
            a.len--;
        }
    }

    return a;
}
str8 Str8Trim(str8 str)
{
    return Str8TrimEnd(Str8TrimStart(str));
}

str8 Str8ChopPast(str8 str, str8 past, StrMatchFlags flags)
{
    u64 lastIndex = Str8FindSubStr8(str,
                                    past,
                                    0, 
                                    flags);
    if (lastIndex < str.len)
    {
        str.len = lastIndex;
    }

    return str;
}

str8 Str8ChopBefore(str8 str, str8 before, StrMatchFlags flags)
{
    u64 lastIndex = Str8FindSubStr8(str,
                                    before,
                                    0, 
                                    flags);
    if (lastIndex < str.len)
    {
        str.data += lastIndex + before.len;
        str.len = str.len - (lastIndex + before.len);
    }

    return str;
}

str8 Str8ChopPastLastSlash(str8 str)
{
    return Str8ChopPast(str, STR8_LIT("/"), STR_MATCHFLAGS_SLASH_INSENSITIVE|STR_MATCHFLAGS_FIND_LAST);
}

str8 Str8Lower(Arena *arena, str8 str)
{
    str8 ret = {0};
    ret.len = str.len;
    ret.data = arenaPushArray(arena, u8, ret.len);

    for(u64 i = 0; i < ret.len; i++)
    {
        if (BASE_ISALPHA(str.data[i]) && str.data[i] <= 'Z')
        {
            ret.data[i] = 'a' + (str.data[i] - 'A');
        }
        else
        {
            ret.data[i] = str.data[i];
        }
    }

    return ret;
}

u64 Str8CountOccurance(str8 str, str8 needle, StrMatchFlags matchFlags)
{
    u64 count = 0;
    u64 index = 0;
    while(index != str.len)
    {
        index = Str8FindSubStr8(str, needle, index, matchFlags);
        count++;

        index += needle.len;
    }

    return count;
}

str8 Str8FromU8Array(U8Array arr)
{
    return baseStr8(arr.data, arr.len);
}

// conversions
DecodeCodePointInfo DecodeCodepointFromUtf8(u8 *bytes, u64 remainingLen)
{
    BASE_UNUSED_PARAM(remainingLen);

    DecodeCodePointInfo dp = {0};
    if (bytes[0] < 0b10000000)
    {
        dp.advance = 1;
        dp.codepoint = bytes[0];
    }
    else if(bytes[0] < 0b11100000)
    {
        u8 b1 = (bytes[0] & 0b00011111);
        u8 b2 = (bytes[1] & 0b00111111);

        u32 codepoint = (b1 << 6) | b2;

        dp.advance = 2;
        dp.codepoint = codepoint;
    }
    else if(bytes[0] < 0b11110000)
    {
        u8 b1 = (bytes[0] & 0b00001111);
        u8 b2 = (bytes[1] & 0b00111111);
        u8 b3 = (bytes[2] & 0b00111111);

        u32 codepoint = (b1 << 12) | (b2 << 6) | b3;

        dp.advance = 3;
        dp.codepoint = codepoint;
    }
    else if(bytes[0] < 0b11111000)
    {
        u8 b1 = (bytes[0] & 0b00000111);
        u8 b2 = (bytes[1] & 0b00111111);
        u8 b3 = (bytes[2] & 0b00111111);
        u8 b4 = (bytes[3] & 0b00111111);

        u32 codepoint = (b1 << 18) | (b2 << 12) | (b3 << 6) | b4;

        dp.advance = 4;
        dp.codepoint = codepoint;
    }

    return dp;
}
DecodeCodePointInfo DecodeCodepointFromUtf16(u16 *doubles, u64 remainingLen)
{
    BASE_UNUSED_PARAM(remainingLen);
    
    DecodeCodePointInfo dp = {0};
    dp.advance = 1;
    dp.codepoint = (u32)doubles[0];
    if((doubles[0] >= 0xd800) && (doubles[0] < 0xdc00) && (doubles[1] >= 0xdc00) && (doubles[1] < 0xe000))
    {
        u16 b1 = (doubles[0] - 0xD800) << 10;
        u16 b2 = (doubles[1] - 0xDC00);

        dp.codepoint = (b1 | b2) + 0x10000;
        dp.advance = 2;
    }

    return dp;
}

// outbuf should be an array of 2 u16s
u32 baseStringsUtf16FromCodepoint(u32 codepoint, u16 outBuf[2])
{
    u32 encodingLength = 0;

    if (codepoint < 0x10000)
    {
        outBuf[0] = (u16)codepoint;
        encodingLength = 1;
    }
    else
    {
        u32 a = codepoint - 0x10000;
        outBuf[0] = (u16) (0xD800 + (a >> 10));
        outBuf[1] = (u16) (0xDC00 + (a & (0b00000000001111111111)));
        encodingLength = 2;
    }

    return encodingLength;
}

// outbuf should be an array of 4 u8s
u32 baseStringsUtf8FromCodepoint(u32 codepoint, u8 outBuf[4])
{
    u32 encodingLength = 0;

    if (codepoint < 0b10000000)
    {
        outBuf[0] = (u8)codepoint;
        encodingLength = 1;
    }
    else if(codepoint <= 0b11111111111)
    {
        outBuf[0] = (u8) (0b11000000 | (codepoint >> 6));
        outBuf[1] = (u8) (0b10000000 | ((codepoint & 0b00000111111)));
        encodingLength = 2;
    }
    else if(codepoint <= 0xffff)
    {
        outBuf[0] = (u8) (0b11100000 | (codepoint >> 12));
        outBuf[1] = (u8) (0b10000000 | ((codepoint >> 6) & 0b111111));
        outBuf[2] = (u8) (0b10000000 | ((codepoint & 0b111111)));
        encodingLength = 3;
    }
    else if(codepoint <= 0x10FFFF)
    {
        outBuf[0] = (u8) (0b11110000 | (codepoint >> 18));
        outBuf[1] = (u8) (0b10000000 | ((codepoint >> 12) & 0b111111));
        outBuf[2] = (u8) (0b10000000 | ((codepoint >> 6) & 0b111111));
        outBuf[3] = (u8) (0b10000000 | ((codepoint & 0b1111111)));
        encodingLength = 4;
    }

    return encodingLength;
}

str8 Str8FromFromStr16(Arena *arena, str16 str)
{
    str8 outStr = {0};
    U8List utf8bytes = {0}; 
    u16 *doubles = str.data;

    ArenaTemp temp = baseTempBegin(&arena, 1);
    {
        u64 strByteLength = 0;
        for(u64 i = 0; i < str.len;)
        {
            DecodeCodePointInfo dp = DecodeCodepointFromUtf16(doubles + i, str.len - i);
            i += dp.advance;

            u8 utf8Buf[4] = {0};
            u32 encodingLength = baseStringsUtf8FromCodepoint(dp.codepoint, utf8Buf);
            strByteLength += encodingLength;

            switch(encodingLength)
            {
                case 1:
                {
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[0]);
                }break;
                case 2:
                {
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[0]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[1]);
                }break;
                case 3:
                {
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[0]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[1]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[2]);
                }break;
                case 4:
                {
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[0]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[1]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[2]);
                    U8ListPushLast(temp.arena, &utf8bytes, utf8Buf[3]);
                }break;
            }
        }

        U8ListPushLast(temp.arena, &utf8bytes, 0);

        outStr.data = U8ListFlattenToArray(arena, &utf8bytes).data;
        outStr.len = strByteLength;
    }
    baseTempEnd(temp);

    return outStr;
}
str16 Str16FromFromStr8(Arena *arena, str8 str)
{
    str16 outStr = {0};
    U16List utf16bytes = {0}; 
    u8 *bytes = str.data;

    ArenaTemp temp = baseTempBegin(&arena, 1);
    {
        u64 strByteLength = 0;
        for(u64 i = 0; i < str.len;)
        {
            DecodeCodePointInfo dp = DecodeCodepointFromUtf8(bytes + i, str.len - i);
            i += dp.advance;

            u16 utf16Buf[2] = {0};
            u32 encodingLength = baseStringsUtf16FromCodepoint(dp.codepoint, utf16Buf);
            strByteLength += encodingLength;

            U16ListPushLast(temp.arena, &utf16bytes, utf16Buf[0]);
            if(encodingLength > 1) U16ListPushLast(temp.arena, &utf16bytes, utf16Buf[1]);
        }

        U16ListPushLast(temp.arena, &utf16bytes, 0);

        outStr.data = U16ListFlattenToArray(arena, &utf16bytes).data;
        outStr.len = strByteLength;
    }
    baseTempEnd(temp);

    return outStr;
}

u64 U64FromStr8Ex(str8 str, i64 *len)
{
    *len = 0;
    u64 num = 0;
    if (!BASE_NULL_OR_EMPTY(str))
    {
        if((str.data[0] == '0') && (str.data[1] == 'x'))
        {
            //hex number
            str = Str8Skip(str, 2);
            *len += 2;

            for(u64 i = 0; i < str.len && BASE_ISHEXDIGIT(str.data[i]); i++)
            {
                *len += 1;
                num = (num * 16) + (u8)baseCharHexDigitToU8(str.data[i]);
            }
        }
        else if((str.data[0] == '0') && (str.data[1] == 'b'))
        {
            //binary number
            str = Str8Skip(str, 2);
            *len += 2;

            for(u64 i = 0; i < str.len && BASE_ISBINDIGIT(str.data[i]); i++)
            {
                *len += 1;
                num = (num * 2) + (u8)baseCharBinDigitToU8(str.data[i]);
            }
        }
        else
        {
            for(u64 i = 0; i < str.len && BASE_ISDIGIT(str.data[i]); i++)
            {
                *len += 1;
                num = (num * 10) + (u8)baseCharDigitToU8(str.data[i]);
            }
        }
    }

    return num;
}

u64 U64FromStr8(str8 str)
{
    u64 num = 0;
    if (!BASE_NULL_OR_EMPTY(str))
    {
        if((str.data[0] == '0') && (str.data[1] == 'x'))
        {
            //hex number
            str = Str8Skip(str, 2);

            for(u64 i = 0; i < str.len && BASE_ISHEXDIGIT(str.data[i]); i++)
            {
                num = (num * 16) + (u8)baseCharHexDigitToU8(str.data[i]);
            }
        }
        else if((str.data[0] == '0') && (str.data[1] == 'b'))
        {
            //binary number
            str = Str8Skip(str, 2);

            for(u64 i = 0; i < str.len && BASE_ISBINDIGIT(str.data[i]); i++)
            {
                num = (num * 2) + (u8)baseCharBinDigitToU8(str.data[i]);
            }
        }
        else
        {
            for(u64 i = 0; i < str.len && BASE_ISDIGIT(str.data[i]); i++)
            {
                num = (num * 10) + (u8)baseCharDigitToU8(str.data[i]);
            }
        }
    }

    return num;
}

i64 I64FromStr8Ex(str8 str, i64 *len)
{
    i8 sign = 1;
    i64 num = 0;
    *len = 0;
    if (!BASE_NULL_OR_EMPTY(str))
    {
        switch (str.data[0])
        {
            case '+': 
            {
                sign = 1; 
                *len += 1;
                str = Str8Skip(str, 1);
            }break;
            case '-':
            {
                sign = -1; 
                *len += 1;
                str = Str8Skip(str, 1);
            }break;
        }

        i64 len2 = 0;
        num = (i64)U64FromStr8Ex(str, &len2);

        *len += len2;
    }

    return num * sign;
}
i64 I64FromStr8(str8 str)
{
    i8 sign = 1;
    i64 num = 0;
    if (!BASE_NULL_OR_EMPTY(str))
    {
        switch (str.data[0])
        {
            case '+': 
            {
                sign = 1; 
                str = Str8Skip(str, 1);
            }break;
            case '-':
            {
                sign = -1; 
                str = Str8Skip(str, 1);
            }break;
        }

        num = (i64)U64FromStr8(str);
    }

    return num * sign;
}

bool U64TryFromStr8(str8 str, u64 *num)
{
    *num = 0;

    bool hex = false;
    u64 i = 0;
    if (Str8StartsWith(str, STR8_LIT("-"), 0))
    {
        return false;
    }

    if (Str8StartsWith(str, STR8_LIT("0x"), STR_MATCHFLAGS_CASE_INSENSITIVE))
    {
        hex = true;
        i += 2;
    } 
    else if (Str8StartsWith(str, STR8_LIT("0b"), STR_MATCHFLAGS_CASE_INSENSITIVE))
    {
        i += 2;
    }

    for(; i < str.len; i++)
    {
        if ((hex && !BASE_ISHEXDIGIT(str.data[i])) || 
            (!hex && !BASE_ISDIGIT(str.data[i])))
        {
            return false;
        }
    }

    *num = U64FromStr8(str);
    return true;
}
bool I64TryFromStr8(str8 str, i64 *num)
{
    *num = 0;

    bool hex = false;
    u64 i = 0;
    if (Str8StartsWith(str, STR8_LIT("-"), 0))
    {
        i += 1;
    }
    else if (Str8StartsWith(str, STR8_LIT("+"), 0))
    {
        i += 1;
    }

    if (Str8StartsWith(str, STR8_LIT("0x"), STR_MATCHFLAGS_CASE_INSENSITIVE))
    {
        hex = true;
        i += 2;
    } 
    else if (Str8StartsWith(str, STR8_LIT("0b"), STR_MATCHFLAGS_CASE_INSENSITIVE))
    {
        i += 2;
    }

    for(; i < str.len; i++)
    {
        if ((hex && !BASE_ISHEXDIGIT(str.data[i])) || 
            (!hex && !BASE_ISDIGIT(str.data[i])))
        {
            return false;
        }
    }

    *num = I64FromStr8(str);
    return true;
}

f64 F64FromStr8Ex(str8 str, i64 *len)
{
    i64 sign = 1;

    *len = 0;
    switch (str.data[0])
    {
        case '+': 
        {
            sign = 1; 
            str = Str8Skip(str, 1);
            *len += 1;
        }break;
        case '-':
        {
            sign = -1; 
            str = Str8Skip(str, 1);
            *len += 1;
        }break;
    }

    f64 num = 0;
    f64 tenDecimalPower = 10;
    bool seenDot = false;
    bool seenDigit = false;
    for (u64 i = 0; i < str.len; i++)
    {
        if (BASE_ISDIGIT(str.data[i]))
        {
            seenDigit = true;
            if (!seenDot)
            {
                num = (num * 10) + (u8)baseCharDigitToU8(str.data[i]);
            }
            else
            {
                num += (f64)baseCharDigitToU8(str.data[i]) / tenDecimalPower;
                tenDecimalPower *= 10;
            }

            *len += 1;
        }
        else if (str.data[i] == 'e' && seenDigit)
        {
            *len += 1;
            i64 len2 = 0;
            i64 exp = I64FromStr8Ex(baseStr8(str.data + i + 1, str.len - i - 1), &len2);

            *len += len2;
            return num * (f64)sign * pow(10.0, (f64)exp);
        }
        else if (str.data[i] == '.')
        {
            seenDot = true;
            *len += 1;
        }
        else
        {
            break;
        }
    }

    return num * (f64)sign;
}

f64 F64FromStr8(str8 str)
{
    i64 sign = 1;

    switch (str.data[0])
    {
        case '+': 
        {
            sign = 1; 
            str = Str8Skip(str, 1);
        }break;
        case '-':
        {
            sign = -1; 
            str = Str8Skip(str, 1);
        }break;
    }

    f64 num = 0;
    f64 tenDecimalPower = 10;
    bool seenDot = false;
    bool seenDigit = false;
    for (u64 i = 0; i < str.len; i++)
    {
        if (BASE_ISDIGIT(str.data[i]))
        {
            seenDigit = true;
            if (!seenDot)
            {
                num = (num * 10) + (u8)baseCharDigitToU8(str.data[i]);
            }
            else
            {
                num += (f64)baseCharDigitToU8(str.data[i]) / tenDecimalPower;
                tenDecimalPower *= 10;
            }
        }
        else if (str.data[i] == 'e' && seenDigit)
        {
            i64 exp = I64FromStr8(baseStr8(str.data + i + 1, str.len - i - 1));
            return num * (f64)sign * pow(10.0, (f64)exp);
        }
        else if (str.data[i] == '.')
        {
            seenDot = true;
        }
        else
        {
            break;
        }
    }

    return num * (f64)sign;
}
bool F64TryFromStr8(str8 str, f64 *num)
{
    *num = 0;

    u64 i = 0;
    if (Str8StartsWith(str, STR8_LIT("-"), 0))
    {
        i += 1;
    }
    else if (Str8StartsWith(str, STR8_LIT("+"), 0))
    {
        i += 1;
    }

    if (Str8CountOccurance(str, STR8("."), 0) > 1 ||
        Str8CountOccurance(str, STR8("e"), STR_MATCHFLAGS_CASE_INSENSITIVE) > 1)
    {
        return false;
    }

    // first 'digit' shouldnt be 'e'
    if (str.len && (str.data[0] == 'e' || str.data[0] == 'E'))
    {
        return false;
    }

    bool seenE = false;
    for(; i < str.len; i++)
    {
        if (str.data[i] == 'E' || str.data[i] == 'e')
        {
            seenE = true;
            i++;
            break;
        }
        else if (!BASE_ISDIGIT(str.data[i]) && str.data[i] != '.')
        {
            return false;
        }
    }

    if (seenE)
    {
        i64 exp = 0;
        if (!I64TryFromStr8(Str8SubStr8(str, i, str.len), &exp))
        {
            return false;
        }
    }

    *num = F64FromStr8(str);
    return true;
}

StrFmtSpecParamTableEntry *StrFmtFindParam(StrFmtSpecTableEntry *entry, str8 param)
{
    for(u64 i = 0; i < STR_FMT_SPEC_MAX_PARAMS; i++)
    {
        if(Str8Equals(param, entry->params[i].name, STR_MATCHFLAGS_CASE_INSENSITIVE))
        {
            return entry->params + i;
        }
    }

    return null;
}

str8 Str8ParseIdentifier(str8 str, bool allowAccess)
{
    str8 identifier = str;
    identifier.len = 0;

    u8 *bufEnd = str.data + str.len;
    u8 *ch = str.data;
    while (ch < bufEnd && (BASE_ISALPHA(*ch) || *ch == '_' || (identifier.len > 0 && BASE_ISDIGIT(*ch))))
    {
        identifier.len++;

        ch++;
    }

    if (allowAccess)
    {
        str = Str8Skip(str, identifier.len);
        while (str.len && str.data[0] == '.')
        {
            str = Str8Skip(str, 1);
            if (str.len && (BASE_ISALPHA(str.data[0]) || str.data[0] == '_'))
            {
                str8 i = Str8ParseIdentifier(str, true);

                str = Str8Skip(str, i.len);
                identifier.len += i.len + 1;
            }
            else
            {
                break;
            }
        }
    }

    return identifier;
}
StrFmtSpec Str8ParseFmtSpec(char *begin)
{
    StrFmtSpec spec = {0};

    if (*begin == '{')
    {
        spec.kind = STR_FMT_SPEC_ESCAPED;
        return spec;
    }

    str8 content = {.data = (u8*)begin, .len = 0};

    u64 brackCount = 1;
    for (; *begin != '\0'; begin++)
    {
        switch (*begin)
        {
            case '{':
            {
                brackCount++;
                content.len++;
            }break;
            case '}':
            {
                brackCount--;

                if (brackCount == 0)
                {
                    goto END_LOOP;
                }
                else
                {
                    content.len++;
                }
            }break;

            default:
            {
                content.len++;
            }break;
        }
    }
END_LOOP:

    // didnt find any closing '}'
    if (*begin == '\0')
    {
        spec.kind = STR_FMT_SPEC_INVALID;
        return spec;
    }

    str8 remaining = content;
    spec.advanceAmount = content.len;

    remaining = Str8Trim(content);
START:
    if (!BASE_ANY(remaining))
    {
        spec.kind = STR_FMT_SPEC_ANY;
    }
    else if (BASE_ISDIGIT(remaining.data[0]))
    {
        i64 len = 0;
        u64 readNumber = U64FromStr8Ex(remaining, &len);

        remaining = Str8Skip(remaining, len);
        remaining = Str8TrimStart(remaining);

        if (remaining.data[0] == '.')
        {
            spec.overrideInfo = true;
            spec.info.memb.name = Str8Skip(remaining, 1);
            spec.vaArg.asU64 = readNumber;
            spec.kind = STR_FMT_SPEC_REF;
        }
        else if (remaining.data[0] == ':')
        {
            remaining = Str8Skip(remaining, 1);

            if (readNumber == 0)
            {
                spec.info.padWithZero = true;
            }
            else
            {
                spec.info.width = readNumber;
            }

            goto START;
        }
        else
        {
            spec.vaArg.asU64 = readNumber;
            spec.kind = STR_FMT_SPEC_REF;
        }
    }
    else if (remaining.data[0] == '.')
    {
        spec.kind = STR_FMT_SPEC_MEMB;
        spec.info.memb.name = Str8Skip(remaining, 1);
        return spec;
    }
    ////
    else
    {
        spec.advanceAmount = content.len;
        StrFmtSpecTableEntry *found = null;
        for (u64 i = 0; i < BASE_ARRAY_SIZE(gStrSpecs); i++)
        {
            StrFmtSpecTableEntry *curr = gStrSpecs + i;

            if (Str8StartsWith(content, curr->name, STR_MATCHFLAGS_CASE_INSENSITIVE))
            {
                found = curr;
                break;
            }
        }


        if (found != null)
        {
            spec.kind = found->kind;

            remaining = Str8Skip(remaining, found->name.len);

            for (; !BASE_NULL_OR_EMPTY(remaining); )
            {
                remaining = Str8TrimStart(remaining);
                str8 name = Str8ParseIdentifier(remaining, false);

                if (!BASE_NULL_OR_EMPTY(name))
                {
                    StrFmtSpecParamTableEntry *foundParam = StrFmtFindParam(found, name);

                    if (foundParam != null)
                    {
                        remaining = Str8Skip(remaining, name.len);
                        remaining = Str8TrimStart(remaining);
                        
                        if (foundParam->hasValue)
                        {
                            if (remaining.data[0] == '{')
                            {
                                remaining = Str8Skip(remaining, 1);

                                str8 val = remaining;
                                val.len = 0;
                                while (val.len < remaining.len && val.data[val.len] != '}')
                                {
                                    val.len++;
                                }
                                StrFmtSpecParam *dest = (StrFmtSpecParam*)((u8*)&spec + foundParam->offset);

                                dest->asStr8 = val;

                                remaining = Str8Skip(remaining, val.len + 1);
                                remaining = Str8TrimStart(remaining);
                            }
                            else
                            {
                                break;
                            }
                        }
                        else
                        {
                            StrFmtSpecParam *dest = (StrFmtSpecParam*)((u8*)&spec + foundParam->offset);

                            dest->isFlag = true;
                            dest->asBool = true;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }

            return spec;
        }
    }

    if (spec.kind == STR_FMT_SPEC_NONE)
    {
        spec.kind = STR_FMT_SPEC_INVALID;
    }

    return spec;
}

bool Str8TryParseFmtSpecs(Arena *arena, StrFmtSpecList *specs, char *fmt, va_list va)
{
    for (; *fmt != '\0'; fmt++)
    {
        switch (*fmt)
        {
            case '{':
            {
                switch (*(fmt + 1))
                {
                    default:
                    {
                        fmt = fmt + 1;
                        StrFmtSpec *spec = arenaPushType(arena, StrFmtSpec);
                        *spec = Str8ParseFmtSpec(fmt);
                        if (spec->kind == STR_FMT_SPEC_INVALID)
                        {
                            return false;
                        }
                        else if (spec->kind == STR_FMT_SPEC_I32)
                        {
                            spec->vaArg.asI64 = va_arg(va, i32);
                        }
                        else if (spec->kind == STR_FMT_SPEC_F32)
                        {
                            spec->vaArg.asF64 = va_arg(va, f64);
                        }
                        else if (spec->kind == STR_FMT_SPEC_STR8)
                        {
                            spec->vaArg.asStr8 = va_arg(va, str8);
                        }
                        else if (spec->kind == STR_FMT_SPEC_ANY)
                        {
                            spec->vaArg.asAny = va_arg(va, Any);
                        }
                        else if (spec->kind == STR_FMT_SPEC_DECONSTRUCT)
                        {
                            spec->vaArg.asAny = va_arg(va, Any);
                        }
                        else if (spec->kind == STR_FMT_SPEC_LIST)
                        {
                            spec->vaArg.asAny = va_arg(va, Any);
                        }
                        else if (spec->kind == STR_FMT_SPEC_BOOL)
                        {
                            spec->vaArg.asStr8 = va_arg(va, int) ? STR8("true") : STR8("false");
                        }
                        else if (spec->kind == STR_FMT_SPEC_MEMB)
                        {
                            spec->vaArg.asAny = va_arg(va, Any);
                        }

                        StrFmtSpecListPushNodeLast(specs,  spec);

                        fmt += spec->advanceAmount;
                    }break;
                }
            }break;

            default:
            {
                // nothing
            }break;
        }
    }

    return true;
}

str8 Str8PushFmt2SourceLoc(Arena *arena, SourceLoc loc, char *fmt, ...)
{
    va_list vlist;
    va_start(vlist, fmt);

    U8ChunkList list = {0};

    ArenaTemp temp = baseTempBegin(&arena, 1);

    str8 str = STR8_EMPTY;

    StrFmtSpecList specs = {0};
    // you cant use vlist after this call undefined behaviour, it goes corrupt on linux
    if (Str8TryParseFmtSpecs(temp.arena, &specs, fmt, vlist))
    {
        StrFmtSpec val = *specs.first;
        StrFmtSpec *cursor = specs.first;

        char *ch = fmt;
        for (; *ch != '\0'; ch++)
        {
            bool infoOverriden = false;
            StrFmtSpecInfo overridenInfo = {0};

            if (cursor != null && cursor->kind == STR_FMT_SPEC_REF)
            {
                u64 index = 0;
                BASE_LIST_FOREACH(StrFmtSpec, s, specs)
                {
                    if (s->kind == STR_FMT_SPEC_REF)
                    {
                        continue;
                    }

                    if (index == cursor->vaArg.asU64)
                    {
                        val = *s;
                        val.info = cursor->overrideInfo ? cursor->info : s->info;
                        break;
                    }
                    
                    index++;
                }
            }
            else
            {
                val = *cursor;
            }

            switch (*ch)
            {
                case '{':
                {
                    switch (*(ch + 1))
                    {
                        default:
                        {
                            ch = ch + 1;

                            if (val.kind == STR_FMT_SPEC_ESCAPED)
                            {
                                U8ChunkListPushLast(temp.arena, &list, (char)(*ch));
                            }
                            else if (val.kind == STR_FMT_SPEC_MEMB)
                            {
                                Any any = val.vaArg.asAny;
                                if (any.info->isStructUnion && any.info->structunion != null)
                                {
                                    Any membAny = StructGetMembValue(any, infoOverriden ? overridenInfo.memb.name : val.info.memb.name);
                                    if (membAny.info != null)
                                    {
                                        str8 membStr = Str8PushPrintf( temp.arena, "%Q", membAny);
                                        for(i64 i = 0; i < ((i64)val.info.width - (i64)membStr.len); i++)
                                        {
                                            if (!val.info.padWithZero)
                                            {
                                                U8ChunkListPushLast(temp.arena, &list, (u8)' ');
                                            }
                                            else
                                            {
                                                U8ChunkListPushLast(temp.arena, &list, (u8)'0');
                                            }
                                        }
                                        U8ChunkListPushStr8Last(temp.arena, &list, membStr);
                                    }
                                }
                                else
                                {
                                    U8ChunkListPushStr8Last(temp.arena, &list, STR8("!!expected struct/union!!"));
                                }
                            }
                            else if (val.kind == STR_FMT_SPEC_I32)
                            {
                                str8 numStr = Str8PushPrintf( temp.arena, "%lld", val.vaArg.asI64);

                                for(u64 i = 0; (i64)i < numStr.len - (i64)val.info.width; i++)
                                {
                                    if (!val.info.padWithZero)
                                    {
                                        U8ChunkListPushLast(temp.arena, &list, (u8)' ');
                                    }
                                    else
                                    {
                                        U8ChunkListPushLast(temp.arena, &list, (u8)'0');
                                    }
                                }

                                U8ChunkListPushStr8Last(temp.arena, &list, numStr);
                            }
                            else if (val.kind == STR_FMT_SPEC_F32)
                            {
                                U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%f", val.vaArg.asF64));
                            }
                            else if (val.kind == STR_FMT_SPEC_STR8)
                            {
                                U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%S", val.vaArg.asStr8));
                            }
                            else if (val.kind == STR_FMT_SPEC_BOOL)
                            {
                                U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%S", val.vaArg.asStr8));
                            }
                            else if (val.kind == STR_FMT_SPEC_ANY)
                            {
                                AnyFormatter formatter = gDefaultAnyToFormatter;
                                formatter.allowList = val.info.allowList.asBool;

                                U8ChunkListPushStr8Last(temp.arena, &list, Str8PushFromAnyEx(temp.arena, val.vaArg.asAny, formatter));
                            }
                            else if (val.kind == STR_FMT_SPEC_LIST)
                            {
                                AnyFormatter formatter = gDefaultAnyToFormatter;
                                formatter.allowList = true;

                                U8ChunkListPushStr8Last(temp.arena, &list, Str8PushFromAnyEx(temp.arena, val.vaArg.asAny, formatter));
                            }
                            else if (val.kind == STR_FMT_SPEC_DECONSTRUCT)
                            {
                                Any any = val.vaArg.asAny;
                                if (any.info->isStructUnion && any.info->structunion != null)
                                {
                                    for(u64 i = 0; i < any.info->structunion->membs->len; i++)
                                    {
                                        if (any.info->structunion->membs->data[i].flags & STRUCT_MEMB_IGNOREPRINT_FLAG)
                                        {
                                            continue;
                                        }

                                        Any membAny = {0};
                                        membAny.data = (u8*)any.data + any.info->structunion->membs->data[i].offset;
                                        membAny.info = any.info->structunion->membs->data[i].type;

                                        if (val.info.decons.showNames.asBool)
                                        {
                                            U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%S: ", any.info->structunion->membs->data[i].name));
                                        }

                                        U8ChunkListPushStr8Last(temp.arena, &list, Str8PushFromAnyEx(temp.arena, membAny, (AnyFormatter){.derefPtr.enabled = val.info.decons.shouldDeref.asBool, .derefPtr.maxRecursion = 4}));

                                        if (i < any.info->structunion->membs->len - 1)
                                        {
                                            U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%S", val.info.decons.sep.asStr8));
                                        }
                                    }
                                }
                                else if (any.info->kind == TYPE_ARRAY)
                                {
                                    for (u64 i = 0; i < any.info->array.size; i++)
                                    {
                                        Any a = {0};
                                        a.data = (u8*)any.data + i * any.info->array.base->size;
                                        a.info = any.info->array.base;

                                        U8ChunkListPushStr8Last(temp.arena, &list, Str8PushFromAnyEx(temp.arena, a, (AnyFormatter){.derefPtr.enabled = val.info.decons.shouldDeref.asBool, .derefPtr.maxRecursion = 4}));

                                        if (i < any.info->array.size - 1)
                                        {
                                            U8ChunkListPushStr8Last(temp.arena, &list, Str8PushPrintf( temp.arena, "%S", val.info.decons.sep.asStr8));
                                        }
                                    }
                                }
                            }

                            // advance by teh cursor amount
                            ch += cursor->advanceAmount;

                            cursor = cursor->next;
                        }break;
                    }
                }break;

                default:
                {
                    U8ChunkListPushLast(temp.arena, &list, (char)(*ch));
                }break;
            }
        }
        
        U8ChunkListPushLast(temp.arena, &list, (char)'\0');

        U8Array flattened = U8ChunkListFlattenToArray(arena, &list);
        // minus 1 to leave the '\0' out of it, but its just to ensure the data has it at the end
        str = baseStr8(flattened.data, flattened.len - 1);
    }
    else
    {
        basePrintf("%S (%lld): Failed to parse format specifiers.\n", loc.file, loc.line);
    }

    va_end(vlist);
    baseTempEnd(temp);

    return str;
}

void Str8ScanFmt( str8 str, char *fmt, ...)
{
    if (BASE_NULL_OR_EMPTY(str))
    {
        return;
    }

    va_list va;
    va_start(va, fmt);

    bool failed = false;
    u8 *chPtr = (u8*)fmt;
    for (; *chPtr != '\0' && str.len && !failed; )
    {
        switch(*chPtr)
        {
            case '{':
            {
                chPtr = chPtr + 1;
                switch (*chPtr)
                {
                    case '{':
                    {
                        if (*chPtr == str.data[0])
                        {
                            str = Str8Skip(str, 1);
                        }
                        else
                        {
                            failed = true;
                        }
                        
                        chPtr = chPtr + 1;
                    }break;

                    default:
                    {
                        StrFmtSpec spec = Str8ParseFmtSpec((char*)chPtr);
                        i64 parsedLen = 0;
                        if (spec.kind == STR_FMT_SPEC_F32)
                        {
                            f32 f = 0;
                            Any any = ANY_REF(f32, f);
                            if (!spec.info.throwAway.asBool)
                            {
                                any.data = va_arg(va, f32 *);
                            }

                            AnyTryPushFromStr8Ex(null, str, &any, gDefaultAnyFromFormatter, &parsedLen);
                        }
                        else if (spec.kind == STR_FMT_SPEC_BOOL)
                        {
                            bool b = 0;
                            Any any = ANY_REF(bool, b);
                            if (!spec.info.throwAway.asBool)
                            {
                                any.data = va_arg(va, bool *);
                            }

                            AnyTryPushFromStr8Ex(null, str, &any, gDefaultAnyFromFormatter, &parsedLen);
                        }
                        else if (spec.kind == STR_FMT_SPEC_STR8)
                        {
                            str8 s = {0};
                            Any any = ANY_REF(str8, s);
                            if (!spec.info.throwAway.asBool)
                            {
                                any.data = va_arg(va, str8 *);
                            }

                            AnyTryPushFromStr8Ex(null, str, &any, gDefaultAnyFromFormatter, &parsedLen);
                        }
                        else if (spec.kind == STR_FMT_SPEC_ANY)
                        {
                            if (!spec.info.throwAway.asBool)
                            {
                                Any a = va_arg(va, Any);

                                AnyFormatter formatter = gDefaultAnyFromFormatter;
                                formatter.allowList = spec.info.allowList.asBool;
                                AnyTryPushFromStr8Ex(null, str, &a, formatter, &parsedLen);
                            }
                            else
                            {
                                // cant throw away, todo error
                            }
                        }
                        else if (spec.kind == STR_FMT_SPEC_IDEN)
                        {
                            if (!spec.info.throwAway.asBool)
                            {
                                str8* s = va_arg(va, str8*);
                                *s = Str8ParseIdentifier(str, false);
                                parsedLen = s->len;
                            }
                            else
                            {
                                str8 s = Str8ParseIdentifier(str, false);
                                parsedLen = s.len;
                            }
                        }

                        str = Str8Skip(str, parsedLen);
                        chPtr += spec.advanceAmount + 1;
                    }break;
                }
            }break;

            default:
            {
                if (isspace(*chPtr) || isspace(str.data[0]))
                {
                    while (*chPtr && isspace(*chPtr))
                    {
                        chPtr++;
                    }

                    while (str.len && isspace(str.data[0]))
                    {
                        str = Str8Skip(str, 1);
                    }
                }
                else if (*chPtr == str.data[0])
                {
                    str = Str8Skip(str, 1);
                    chPtr++;
                }
                else
                {
                    failed = true;
                    chPtr++;
                }
            }break;
        }
    }

    va_end(va);
}

void StrRegexDump(StrRegex regex)
{
    for(u64 i = 0; i < regex.insts.len; i++)
    {
        basePrintf("%3llu: ", i);

        StrRegexInst inst = regex.insts.data[i];
        switch (inst.kind)
        {
            case STR_REGEX_INST_CHAR: basePrintf("CHAR '%c'", inst.ch); break;
            case STR_REGEX_INST_JMP: basePrintf("JMP %llu", inst.x); break;
            case STR_REGEX_INST_SPLIT: basePrintf("SPLIT %llu, %llu", inst.x, inst.y); break;
            case STR_REGEX_INST_MATCH: basePrintf("MATCH"); break;
            case STR_REGEX_INST_DOT: basePrintf("DOT"); break;
            case STR_REGEX_INST_RANGE:
            {
                basePrintf("RANGE [");

                for (u64 s = 0; s < BASE_ARRAY_SIZE(inst.set); s++)
                {
                    for (u64 b = 0; b < 8; b++)
                    {
                        if (1 & (inst.set[s] >> b))
                        {
                            u8 ch = (s * 8) + b;
                            basePrintf("%c", ch);
                        }
                    }
                }

                basePrintf("]");
            }break;
            default:
            {
                basePrintf("INVALID");
            }break;
        }

        basePrintf("\n");
    }
}

StrRegexMatchResult Str8RegexMatchFromStart(StrRegex regex, str8 str)
{
    typedef struct StrRegexBackstackEntry
    {
        str8 s;
        u64 pc;

        struct StrRegexBackstackEntry *next;
        struct StrRegexBackstackEntry *prev;
    }StrRegexBackstackEntry;

    StrRegexBackstackEntry *firstBackstack = null;
    StrRegexBackstackEntry *lastBackstack = null;
    u64 backstackLen = 0;
    
    str8 originalStr = str;
    u64 pc = 0;

    StrRegexMatchResult res = {.matched = false};

    ArenaTemp temp = baseTempBegin(null, 0);
    while (true)
    {
        StrRegexInst inst = regex.insts.data[pc];
        
        switch (inst.kind)
        {
            case STR_REGEX_INST_MATCH:
            {
                res.matched = true;
                res.slice.data = originalStr.data;
                res.slice.len = (u64)(str.data - originalStr.data);

                baseTempEnd(temp);
                return res;
            }break;
            case STR_REGEX_INST_JMP:
            {
                pc = inst.x;
                continue;
            }break;
            case STR_REGEX_INST_SPLIT:
            {
                pc = inst.x;

                StrRegexBackstackEntry *bs = arenaPushType(temp.arena, StrRegexBackstackEntry);
                bs->pc = inst.y;
                bs->s = str;

                BaseDllNodePushLast(firstBackstack, lastBackstack, bs);
                backstackLen++;
                continue;
            }break;
            case STR_REGEX_INST_DOT:
            {
                if (str.len)
                {
                    str = Str8Skip(str, 1);
                    pc++;
                    continue;
                }

            }break;
            case STR_REGEX_INST_RANGE:
            {
                if (str.len)
                {
                    u64 row = str.data[0] / 8;
                    u8 bit = str.data[0] % 8;
                    if (inst.set[row] & (1 << bit))
                    {
                        str = Str8Skip(str, 1);
                        pc++;

                        continue;
                    }
                }
            }break;
            case STR_REGEX_INST_CHAR:
            {
                if (str.len && str.data[0] == inst.ch)
                {
                    str = Str8Skip(str, 1);
                    pc++;

                    continue;
                }
            }break;
            default:
            {
                basePrintf("Unhandled instruction in regex.\n");
            }break;
        }

        if (backstackLen == 0)
        {
            baseTempEnd(temp);
            return (StrRegexMatchResult){.matched = false};
        }

        pc = lastBackstack->pc;
        str = lastBackstack->s;

        BaseDllRemove(firstBackstack, lastBackstack, lastBackstack);
        backstackLen--;
    }

    return res;
}

StrRegexMatchResult Str8RegexMatch(StrRegex regex, str8 str)
{
    if (regex.anchored)
    {
        return Str8RegexMatchFromStart(regex, str);
    }
    else
    {
        while(true)
        {
            if (!BASE_NULL_OR_EMPTY(str))
            {
                StrRegexMatchResult res = Str8RegexMatchFromStart(regex, str);
                if (res.matched)
                {
                    return res;
                }

                str = Str8Skip(str, 1);
            }
            else break;
        }
    }

    return (StrRegexMatchResult){.matched = false};
}

StrRegexMatchResult Str8RegexMatchFromStr8(str8 pattern, str8 str)
{
    ArenaTemp temp = baseTempBegin(null, 0);

    StrRegex regex = Str8RegexCompile(temp.arena, pattern);

    StrRegexMatchResult res = Str8RegexMatch(regex, str);

    baseTempEnd(temp);

    return res;
}
StrRegex Str8RegexCompile(Arena *arena, str8 pattern)
{
    ArenaTemp temp = baseTempBegin(&arena, 1);

    u64 groupStarts[STR_REGEX_MAX_GROUPS] = {0};
    u64 groupStartsLen = 0;

    StrRegex regex = {0};
    regex.insts.data = arenaPushArray(temp.arena, StrRegexInst, 2 * pattern.len + 1);
    u64 currAtomIdx = 0;

    if (pattern.len && pattern.data[0] == '^')
    {
        regex.anchored = true;
        pattern = Str8Skip(pattern, 1);
    }

    while(pattern.len > 0)
    {
        currAtomIdx = regex.insts.len;
        switch(pattern.data[0])
        {
            case '[':
            {
                pattern = Str8Skip(pattern, 1);

                StrRegexInst inst = {.kind = STR_REGEX_INST_RANGE};

                bool negated = false;
                if (pattern.data[0] == '^')
                {
                    negated = true;
                    pattern = Str8Skip(pattern, 1);
                }

                while (pattern.len && pattern.data[0] != ']')
                {
                    u8 start = pattern.data[0];
                    pattern = Str8Skip(pattern, 1);

                    switch (pattern.data[0])
                    {
                        case '-':
                        {
                            pattern = Str8Skip(pattern, 1);
                            u8 end = *pattern.data;
                            if (end == '\\')
                            {
                                end = pattern.data[0];
                                pattern = Str8Skip(pattern, 1);
                            }

                            for (u8 s = start; s <= end; s++)
                            {
                                u64 row = s / 8;
                                inst.set[row] |= (1 << (s % 8));
                            }
                        }break;

                        default:
                        {
                            if (start == '\\')
                            {
                                basePrintf("%c", pattern.data[0]);
                                start = pattern.data[0];
                                pattern = Str8Skip(pattern, 1);
                            }

                            u64 row = start / 8;
                            inst.set[row] |= (1 << (start % 8));
                        }break;
                    }
                }

                if (pattern.data[0] == ']') pattern = Str8Skip(pattern, 1);
                if (negated)
                {
                    for (u64 s = 0; s < BASE_ARRAY_SIZE(inst.set); s++)
                    {
                        inst.set[s] = ~inst.set[s];
                    }
                }
                regex.insts.data[regex.insts.len++] = inst; 
            }break;
            case '(':
            {
                groupStarts[groupStartsLen++] = regex.insts.len;
                pattern = Str8Skip(pattern, 1);
            }break;
            case ')':
            {
                currAtomIdx = groupStarts[--groupStartsLen];
                pattern = Str8Skip(pattern, 1);
            }break;
            case '.':
            {
                regex.insts.data[regex.insts.len++] = (StrRegexInst){.kind = STR_REGEX_INST_DOT,};
                pattern = Str8Skip(pattern, 1);
            }break;
            default:
            {
                regex.insts.data[regex.insts.len++] = (StrRegexInst){.kind = STR_REGEX_INST_CHAR, .ch = pattern.data[0]};
                pattern = Str8Skip(pattern, 1);
            }break;
        }

        if (pattern.len)
        {
            switch (pattern.data[0])
            {
                case '?': // 0 or 1 times
                {
                    // split x, y
                    // char c
                    // 

                    u64 instsRange = regex.insts.len - currAtomIdx;
                    memmove(regex.insts.data + currAtomIdx + 1, regex.insts.data + currAtomIdx, instsRange * sizeof(StrRegexInst));

                    for (u64 j = currAtomIdx + 1; j <= currAtomIdx + instsRange; j++)
                    {
                        switch(regex.insts.data[j].kind)
                        {
                            case STR_REGEX_INST_JMP: regex.insts.data[j].x++; break;
                            case STR_REGEX_INST_SPLIT: regex.insts.data[j].x++; regex.insts.data[j].y++; break;
                            default: break;
                        } 
                    }

                    regex.insts.data[currAtomIdx] = (StrRegexInst){.kind = STR_REGEX_INST_SPLIT, .x = currAtomIdx + 1, .y = currAtomIdx + instsRange + 1};
                    regex.insts.len += 1;

                    pattern = Str8Skip(pattern, 1);

                    if (pattern.len && pattern.data[0] == '?')
                    {
                        u64 t = regex.insts.data[currAtomIdx].y;
                        regex.insts.data[currAtomIdx].y = regex.insts.data[currAtomIdx].x;
                        regex.insts.data[currAtomIdx].x = t;
                        pattern = Str8Skip(pattern, 1);
                    }
                }break;
                case '+': // 1 or more
                {
                    regex.insts.data[regex.insts.len] = (StrRegexInst){.kind = STR_REGEX_INST_SPLIT, .x = currAtomIdx, .y = regex.insts.len + 1};

                    pattern = Str8Skip(pattern, 1);

                    if (pattern.len && pattern.data[0] == '?')
                    {
                        u64 t = regex.insts.data[regex.insts.len].y;
                        regex.insts.data[regex.insts.len].y = regex.insts.data[regex.insts.len].x;
                        regex.insts.data[regex.insts.len].x = t;
                        pattern = Str8Skip(pattern, 1);
                    }

                    regex.insts.len++;
                }break;
                case '*': // 0 or more
                {
                    // split x, y
                    // char c
                    // jmp 0
                    //
                    
                    u64 instsRange = regex.insts.len - currAtomIdx;
                    memmove(regex.insts.data + currAtomIdx + 1, regex.insts.data + currAtomIdx, instsRange * sizeof(StrRegexInst));

                    for (u64 j = currAtomIdx + 1; j <= currAtomIdx + instsRange; j++)
                    {
                        switch(regex.insts.data[j].kind)
                        {
                            case STR_REGEX_INST_JMP: regex.insts.data[j].x++; break;
                            case STR_REGEX_INST_SPLIT: regex.insts.data[j].x++; regex.insts.data[j].y++; break;
                            default: break;
                        } 
                    }

                    regex.insts.data[currAtomIdx] = (StrRegexInst){.kind = STR_REGEX_INST_SPLIT, .x = currAtomIdx + 1, .y = currAtomIdx + instsRange + 2};
                    regex.insts.len += 1;

                    regex.insts.data[regex.insts.len] = (StrRegexInst){.kind = STR_REGEX_INST_JMP, .x = currAtomIdx};
                    regex.insts.len += 1;

                    pattern = Str8Skip(pattern, 1);

                    if (pattern.len && pattern.data[0] == '?')
                    {
                        u64 t = regex.insts.data[currAtomIdx].y;
                        regex.insts.data[currAtomIdx].y = regex.insts.data[currAtomIdx].x;
                        regex.insts.data[currAtomIdx].x = t;
                        pattern = Str8Skip(pattern, 1);
                    }
                }break;
            }
        }
    }

    regex.insts.data[regex.insts.len++] = (StrRegexInst){.kind = STR_REGEX_INST_MATCH};

    StrRegex tempRegex = regex;
    regex.insts.data = arenaPushArray(arena, StrRegexInst, tempRegex.insts.len);
    regex.insts.len = tempRegex.insts.len;
    BASE_MEMCPY(regex.insts.data, tempRegex.insts.data, sizeof(StrRegexInst) * tempRegex.insts.len);

    baseTempEnd(temp);

    return regex;
}
