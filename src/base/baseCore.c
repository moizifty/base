#include <locale.h>
#include <stdarg.h>

#include "baseCore.h"
#include "baseTerm.h"
#include "baseMemory.h"
#include "baseThreads.h"
#include "baseStrings.h"
#include "baseCmdLine.h"
#include "baseLog.h"
#include "baseMetagen.h"
#include "../os/core/osCore.h"

#define STB_SPRINTF_IMPLEMENTATION
#include "thirdparty/ts_stb_sprintf.h"

BASE_CREATE_LL_DEFS(U8ArrayList, U8Array)

void U8ChunkListPushLast(struct Arena *arena, U8ChunkList *l, u8 u)
{
    if(!BASE_ANY_PTR(l) || (l->last->chunk.len >= l->last->cap))
    {
        U8ChunkListNode *n = arenaPushType(arena, U8ChunkListNode);
        n->cap = l->defaultCap == 0 ? BASE_U8CHUNKLIST_DEFAULT_CAP : l->defaultCap;
        n->chunk.data = arenaPushArray(arena, u8, n->cap);
        n->chunk.len = 0;

        BasePtrListNodePushLast(l, n);
    }
    
    l->last->chunk.data[l->last->chunk.len] = u;
    l->last->chunk.len += 1;
    l->totalLen += 1;
}
void U8ChunkListPushStr8Last(struct Arena *arena, U8ChunkList *l, str8 str)
{
    for(u64 i = 0; i < str.len; i++)
    {
        U8ChunkListPushLast(arena, l, str.data[i]);
    }
}
void U8ChunkListPushU64Last(struct Arena *arena, U8ChunkList *l, u64 n)
{
    U8ChunkListPushLast(arena, l, (n & 0xff));
    U8ChunkListPushLast(arena, l, (n & 0xff00) >> 8);
    U8ChunkListPushLast(arena, l, (n & 0xff0000) >> 16);
    U8ChunkListPushLast(arena, l, (n & 0xff000000) >> 24);
    U8ChunkListPushLast(arena, l, (n & 0xff00000000) >> 32);
    U8ChunkListPushLast(arena, l, (n & 0xff0000000000) >> 40);
    U8ChunkListPushLast(arena, l, (n & 0xff000000000000) >> 48);
    U8ChunkListPushLast(arena, l,  (n & 0xff00000000000000) >> 56);
}

U8Array U8ChunkListFlattenToArray(struct Arena *arena, U8ChunkList *l)
{
    U8Array flattened = {0};

    if (!BASE_ANY_PTR(l))
    {
        return flattened;
    }

    flattened.data = arenaPushArray(arena, u8, l->totalLen);
    flattened.len = l->totalLen;

    u64 i = 0;
    BASE_PTR_LIST_FOREACH(U8ChunkListNode, chunk, l)
    {
        for(u64 j = 0; j < chunk->chunk.len; j++)
        {
            flattened.data[i++] = chunk->chunk.data[j];
        }
    }

    return flattened;
}

U8Array U8ArraySkip(U8Array array, u64 amount)
{
    amount = (amount >= array.len) ? array.len : amount;
    array.data += amount;
    array.len -= amount;
    return array;
}
u64 U8ArrayReadLittleEndianU64(U8Array array)
{
    if (array.len < sizeof(u64))
    {
        return 0;
    }

    return ((u64)array.data[7] << 56ull) |
           ((u64)array.data[6] << 48ull) |
           ((u64)array.data[5] << 40ull) |
           ((u64)array.data[4] << 32ull) |
           ((u64)array.data[3] << 24ull) |
           ((u64)array.data[2] << 16ull) |
           ((u64)array.data[1] << 8ull) | 
           ((u64)array.data[0] << 0ull);
}
u64 U8ArrayReadBigEndianU64(U8Array array)
{
    if (array.len < sizeof(u64))
    {
        return 0;
    }

    return ((u64)array.data[0] << 56ull) |
           ((u64)array.data[1] << 48ull) | 
           ((u64)array.data[2] << 40ull) | 
           ((u64)array.data[3] << 32ull) | 
           ((u64)array.data[4] << 24ull) | 
           ((u64)array.data[5] << 16ull) | 
           ((u64)array.data[6] << 8ull) | 
           ((u64)array.data[7] << 0ull);
}
u64 U8ArrayReadU64(U8Array array)
{
    return U8ArrayReadLittleEndianU64(array);
}

u32 U8ArrayReadLittleEndianU32(U8Array array)
{
    if (array.len < sizeof(u32))
    {
        return 0;
    }

    return ((u32)array.data[3] << 24u) |
           ((u32)array.data[2] << 16u) | 
           ((u32)array.data[1] << 8u) | 
           ((u32)array.data[0] << 0u);
}
u32 U8ArrayReadBigEndianU32(U8Array array)
{
    if (array.len < sizeof(u32))
    {
        return 0;
    }

    return ((u32)array.data[0] << 24u) |
           ((u32)array.data[1] << 16u) | 
           ((u32)array.data[2] << 8u) | 
           ((u32)array.data[3] << 0u);
}
u32 U8ArrayReadU32(U8Array array)
{
    return U8ArrayReadLittleEndianU32(array);
}

u16 U8ArrayReadLittleEndianU16(U8Array array)
{
    if (array.len < sizeof(u16))
    {
        return 0;
    }

    return ((u16)array.data[1] << (u16)8) |
           ((u16)array.data[0] << (u16)0);
}
u16 U8ArrayReadBigEndianU16(U8Array array)
{
    if (array.len < sizeof(u16))
    {
        return 0;
    }

    return ((u16)array.data[0] << (u16)8) | 
           ((u16)array.data[1] << (u16)0);
}
u16 U8ArrayReadU16(U8Array array)
{
    return U8ArrayReadLittleEndianU16(array);
}
i16 U8ArrayReadLittleEndianI16(U8Array array)
{
    if (array.len < sizeof(i16))
    {
        return 0;
    }

    return (i16)((i16)array.data[1] << (i16)8) |
           (i16)((i16)array.data[0] << (i16)0);
}
i16 U8ArrayReadBigEndianI16(U8Array array)
{
    if (array.len < sizeof(i16))
    {
        return 0;
    }

    return (i16)((i16)array.data[0] << (i16)8) |
           (i16)((i16)array.data[1] << (i16)0);
}
i16 U8ArrayReadI16(U8Array array)
{
    return U8ArrayReadLittleEndianI16(array);
}

void BaseMainThreadEntry(ProgramMainFunc programMain, i64 argc, char **argv)
{
    setlocale(LC_ALL, ".utf8");
    OSEnableVirtualTerminalSequenceProcessing();

    BaseThreadCtx ctx = baseThreadsCreateCtx();
    baseThreadsSetCtx(&ctx);

    baseThreadsSetName(STR8_LIT("Main Thread"));
    OSSetThreadDebuggerName(OSGetCurrentThread(), STR8_LIT("Main Thread"));

    Str8List argsList = {0};

    for(int i = 1; i < argc; i++)
    {
        Str8ListPushLastPrintf( ctx.scratchArenas[0], &argsList, "%s", argv[i]);
    }

    str8 binaryName = STR8(argv[0]);
    binaryName = Str8ChopBefore(binaryName, STR8("/"), STR_MATCHFLAGS_SLASH_INSENSITIVE | STR_MATCHFLAGS_FIND_LAST);
    binaryName = Str8ChopPast(binaryName, STR8("."), 0);

    OSInit(ctx.scratchArenas[0], binaryName);

    programMain(&argsList);

    logThreadOutputToFile();
}
i64 baseColFprintfV(FILE *fp, const char *fmt, va_list va)
{
    va_list copy;
    va_copy(copy, va);

    i64 res = 0;
    ArenaTemp temp = baseTempBegin(null, 0);
    {
        Str8List strList = {0};
        char buf[100] = {0};
        i64 bufOccupied = 0;
        bool escape = false;

        for(i64 i = 0; fmt[i]; i++)
        {
            switch(fmt[i])
            {
                case '{':
                {
                    if (!escape)
                    {
                        i8 nextChar = fmt[i + 1];
                        switch(nextChar)
                        {
                            case '{': escape = true; break;
                            default:
                            {
                                if (bufOccupied > 0)
                                {
                                    str8 s = Str8PushCopy(temp.arena, baseStr8((u8*)buf, (u64)bufOccupied));
                                    Str8ListPushLast(temp.arena, &strList, s);
                                    bufOccupied = 0;
                                }
                                

                                i64 k = 0;
                                for(k = i + 1; fmt[k] != '}'; k++)
                                {
                                    switch(fmt[k])
                                    {
                                        case 'r':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_FG_RED_CODE, -1);
                                        }break;
                                        case 'g':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_FG_GREEN_CODE, -1);
                                        }break;
                                        case 'b':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_FG_BLUE_CODE, -1);
                                        }break;
                                        case 'o':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_FG_ORANGE_1_CODE, -1);
                                        }break;
                                        case 'u':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_UNDERLINE_CODE, -1);
                                        }break;
                                        case 'B':
                                        {
                                            Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_BOLD_CODE, -1);
                                        }break;
                                    }
                                }
                                if (k == i + 1)
                                {
                                    Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_RESET_CODE, -1);
                                }

                                i = k;
                            }break;
                        }

                        break;
                    }
                    // fallthrough if its escape so it prints it like normal in default case
                    
                }
                default:
                {
                    escape = false;
                    if (bufOccupied + 1 < BASE_ARRAY_SIZE(buf))
                    {
                        buf[bufOccupied++] = fmt[i];
                    }
                    else
                    {
                        buf[bufOccupied] = fmt[i];

                        str8 s = Str8PushCopy(temp.arena, baseStr8((u8*)buf, (u64)bufOccupied));
                        Str8ListPushLast(temp.arena, &strList, s);
                        bufOccupied = 0;
                    }
                }break;
            }
        }

        if(bufOccupied > 0)
        {
            Str8ListPushLast(temp.arena, &strList, baseStr8((u8*)buf, (u64)bufOccupied));
        }

        Str8ListPushLastPrintf( temp.arena, &strList, BASE_TERMINAL_RESET_CODE, -1);

        str8 finalStr = Str8ListJoin(temp.arena, &strList, null);
        i64 needed = stbsp_vsnprintf(null, 0, (char *)finalStr.data, va) + 1;

        i8 *data = arenaPush(temp.arena, (u64)needed);
        res = stbsp_vsnprintf((char*)data, (int)needed, (char *)finalStr.data, copy);

        fprintf(fp, "%.*s", (int)res, data);
    }

    baseTempEnd(temp);

    return res;
}
i64 baseColFprintf(FILE *fp, const char *fmt, ...)
{
    va_list list;
    va_start(list, fmt);

    i64 res = baseColFprintfV(fp, fmt, list);
    
    va_end(list);
    return res;
}

i8 baseCharHexDigitToU8(u8 ch)
{
    if((ch >= '0') && (ch <= '9'))
    {
        return ch - '0';
    }
    else if((ch >= 'a') && (ch <= 'f'))
    {
        return 10 + (ch - 'a');
    }
    else if((ch >= 'A') && (ch <= 'Z'))
    {
        return 10 + (ch - 'A');
    }

    return -1;
}

i8 baseCharBinDigitToU8(u8 ch)
{
    switch(ch)
    {
        case '0': return 0;
        case '1': return 1;
    }

    return -1;
}

i8 baseCharDigitToU8(u8 ch)
{
    return ch - '0';
}

u8* baseMemcpyBigEndian(void *dst, void* src, u64 size)
{
    for(u64 i = 0; i < size; i++)
    {
        ((u8 *)dst)[(size - 1) - i] = ((u8 *)src)[i];
    }

    return dst;
}
i16 baseConvertToBigEndianI16(i16 num)
{
    return (num << 8) | (num >> 8);
}
i16 baseConvertToLittleEndianI16(i16 num)
{
    return (num >> 8) | (num << 8);
}
i32 baseConvertToBigEndianI32(i32 num)
{
    i8 *bytes = (i8*)&num;
    return (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];
}
i32 baseConvertToLittleEndianI32(i32 num)
{
    i8 *bytes = (i8*)&num;
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

u16 baseConvertToBigEndianU16(u16 num)
{
    return (num << 8) | (num >> 8);
}
u16 baseConvertToLittleEndianU16(u16 num)
{
    return (num >> 8) | (num << 8);
}
u32 baseConvertToBigEndianU32(u32 num)
{
    u8 *bytes = (u8*)&num;
    return (bytes[3] << 24u) | (bytes[2] << 16u) | (bytes[1] << 8u) | bytes[0];
}
u32 baseConvertToLittleEndianU32(u32 num)
{
    u8 *bytes = (u8*)&num;
    return (bytes[0] << 24u) | (bytes[1] << 16u) | (bytes[2] << 8u) | bytes[3];
}