#ifndef BASE_STRING_H
#define BASE_STRING_H

#include "base/baseCore.h"
#include "baseCoreTypes.h"
#include "baseMetagen.h"

#define STR8(CSTRING) (baseStr8((u8*)(CSTRING), strlen(CSTRING)))
#define STR8_LIT(BYTES) (baseStr8((u8*)(BYTES), ((sizeof(BYTES)) - 1)))
#define STR8_LIT_COMP(BYTES) (str8){(u8*)(BYTES), ((sizeof(BYTES)) - 1)}
#define STR8_LIT_COMP_CONST(BYTES) {(u8*)(BYTES), ((sizeof(BYTES)) - 1)}
#define STR16(WCSTRING) (baseStr16((u16*)(WCSTRING), baseStr16DataLen(WCSTRING)))
#define STR16_LIT(STR) (baseStr16((u16*)(STR), BASE_ARRAY_SIZE(STR)))

#define STR8_EMPTY (STR8_LIT(""))

#define Str8PushFmt2(arena, fmt, ...)   Str8PushFmt2SourceLoc(arena, SOURCE_HERE, fmt, __VA_ARGS__)

// i define these here myself instead of using the BASE_CREATE_LL* macros
// because i need custom behaviour for strlists
typedef struct Str8ListNode Str8ListNode;
typedef struct Str8List Str8List;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(Str8Array, str8)

metagen_introspect()
typedef struct Str8ListNode
{
    metagen_introspectptrbase()
	Str8ListNode *next;
	Str8ListNode *prev;
	str8 val;
}Str8ListNode;

metagen_introspect()
typedef struct Str8List
{
    metagen_introspectptrbase()
	Str8ListNode *first;
	Str8ListNode *last;
	u64 len;
	u64 totalSize;
	u64 totalBytes;
}Str8List;

typedef struct Str8ListJoinParams
{
    str8 pre;
    str8 sep;
    str8 post;
}Str8ListJoinParams;

typedef u64 StrMatchFlags;
enum
{
    STR_MATCHFLAGS_CASE_INSENSITIVE  = (1<<0),
    STR_MATCHFLAGS_SLASH_INSENSITIVE = (1<<2),
    STR_MATCHFLAGS_FIND_LAST         = (1<<3),
};

typedef u64 StrSplitFlags;
enum
{
    STR_SPLITFLAGS_DISCARD_EMPTY = (1 << 0),
    STR_SPLITFLAGS_NO_COPY = (1 << 1), // THE str8 in the str8list will not be copies and instead be slices of original str
};

typedef enum StrFmtSpecKind
{
    STR_FMT_SPEC_NONE,
    STR_FMT_SPEC_ESCAPED,
    STR_FMT_SPEC_INVALID,
    STR_FMT_SPEC_I32,
    STR_FMT_SPEC_F32,
    STR_FMT_SPEC_STR8,
    STR_FMT_SPEC_BOOL,
    STR_FMT_SPEC_ANY,
    STR_FMT_SPEC_REF,
    STR_FMT_SPEC_MEMB,
    STR_FMT_SPEC_DECONSTRUCT,
    STR_FMT_SPEC_ONLY,
    STR_FMT_SPEC_LIST,
    STR_FMT_SPEC_IDEN,
}StrFmtSpecKind;

typedef struct StrFmtSpecParam
{
    bool isFlag;
    
    union
    {
        str8 asStr8;
        bool asBool;
    };
}StrFmtSpecParam;

typedef struct StrFmtSpecInfo
{
    union
    {
        struct
        {
            StrFmtSpecParam sep;
            StrFmtSpecParam showNames;
            StrFmtSpecParam shouldDeref;
        }decons;

        struct
        {
            str8 name;
        }memb;
    };

    StrFmtSpecParam throwAway;
    StrFmtSpecParam allowList;

    bool padWithZero;
    u64 width;
}StrFmtSpecInfo;
typedef struct StrFmtSpec
{
    StrFmtSpecKind kind;
    bool overrideInfo;
    union
    {
        i64 asI64;
        u64 asU64;
        f64 asF64;
        str8 asStr8;
        Any asAny;
    }vaArg;

    StrFmtSpecInfo info;

    u64 advanceAmount;

    struct StrFmtSpec *next;
    struct StrFmtSpec *prev;
}StrFmtSpec;

BASE_CREATE_EFFICIENT_LL_DECLS(StrFmtSpecList, StrFmtSpec)

#define STR_FMT_SPEC_MAX_PARAMS (10)

typedef struct StrFmtSpecParamTableEntry
{
    str8 name;
    u64 offset;
    bool hasValue;
}StrFmtSpecParamTableEntry;

typedef struct StrFmtSpecTableEntry
{
    str8 name;
    StrFmtSpecKind kind;

    StrFmtSpecParamTableEntry params[STR_FMT_SPEC_MAX_PARAMS];
}StrFmtSpecTableEntry;

typedef enum StrRegexInstKind
{
    STR_REGEX_INST_NONE,
    STR_REGEX_INST_CHAR,
    STR_REGEX_INST_DOT,
    STR_REGEX_INST_RANGE,
    STR_REGEX_INST_JMP,
    STR_REGEX_INST_SPLIT,
    STR_REGEX_INST_MATCH,
}StrRegexInstKind;

typedef struct StrRegexInst
{
    StrRegexInstKind kind;

    u8 ch;
    u8 set[32]; // 256 bits
    u64 x, y;
}StrRegexInst;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(StrRegexInstArray, StrRegexInst);

typedef struct StrRegex
{
    StrRegexInstArray insts;
    bool anchored;
}StrRegex;

typedef struct StrRegexMatchResult
{
    bool matched;
    str8 slice;
}StrRegexMatchResult;

#define STR_REGEX_MAX_GROUPS    30

StrFmtSpecParamTableEntry *StrFmtFindParam(StrFmtSpecTableEntry *entry, str8 param);
str8 Str8ParseIdentifier(str8 str, bool allowAccess);
StrFmtSpec Str8ParseFmtSpec(char *begin);
bool Str8TryParseFmtSpecs(Arena *arena, StrFmtSpecList *specs, char *fmt, va_list va);
str8 Str8PushFmt2SourceLoc(Arena *arena, SourceLoc loc, char *fmt, ...);
void Str8ScanPrintf( str8 str, char *fmt, ...);

typedef bool (*Str8ListFirstFunc)(Str8ListNode *node);
typedef bool (*Str8ListWhereFunc)(Str8ListNode *node);
Str8ListNode *Str8ListFirst(Str8List *l, Str8ListFirstFunc func);
Str8List Str8ListWhereList(Arena *arena, Str8List *l, Str8ListWhereFunc func);

void Str8ListPushNodeLast(Str8List *l, Str8ListNode *node);
void Str8ListPushNodeFirst(Str8List *l, Str8ListNode *node);
void Str8ListInsertNode(Str8List *l, Str8ListNode *prev, Str8ListNode *node);
void Str8ListPushLast(Arena *arena, Str8List *l, str8 value);
void Str8ListPushFirst(Arena *arena, Str8List *l, str8 value);
void Str8ListPushInsert(Arena *arena, Str8List *l, Str8ListNode *prev, str8 value);
void Str8ListPushLastPrintf( Arena *arena, Str8List *l, const char *fmt, ...);
void Str8ListPopNodeLast(Str8List *l);

void Str8ListPushListLast(Arena *arena, Str8List *l, Str8List* a);

u64 Str8ListFindFirst(Str8List *l, str8 needle, StrMatchFlags flags);
str8 Str8ListJoin(Arena *arena, Str8List *l, Str8ListJoinParams *optionals);
str8 Str8ListNodeJoin(Arena *arena, Str8ListNode *node, Str8ListJoinParams *optionals);
Str8Array Str8ListFlattenToArray(Arena *arena, Str8List *l);

// strings
str8 baseStr8(u8 *bytes, u64 size);
str16 baseStr16(u16 *bytes, u64 size);
str32 baseStr32(u32 *bytes, u64 size);

u64 baseStr16DataLen(u16 *str);

str8 Str8PushCopy(Arena *arena, str8 str);
str8 Str8PushFmtV(Arena *arena, const char *fmt, va_list args);
str8 Str8PushPrintf( Arena *arena, const char* fmt, ...);

bool Str8IsNullOrEmpty(str8 a);
i64 Str8Compare(str8 a, str8 b);
bool Str8Equals(str8 a, str8 b, StrMatchFlags flags);
bool Str8Contains(str8 a, str8 needle, StrMatchFlags flags);
str8 Str8SubStr8(str8 str, u64 start, u64 end);
u64 Str8FindSubStr8(str8 haystack, str8 needle, u64 start_pos, StrMatchFlags flags);
str8 Str8Replace(Arena *arena, str8 str, u8 old, u8 new);
str8 Str8ReplaceStr8(Arena *arena, str8 str, str8 old, str8 new, StrMatchFlags flags);
str8 Str8ReplaceAll(Arena *arena, str8 str, str8 old, str8 new, StrMatchFlags flags);
bool Str8StartsWith(str8 str, str8 startsWith, StrMatchFlags flags);
bool Str8EndsWith(str8 str, str8 endsWith, StrMatchFlags flags);
str8 Str8Skip(str8 str, i64 amount);
Str8List Str8Split(Arena *arena, str8 str, str8 splitWith, StrMatchFlags matchFlags, StrSplitFlags splitFlags);
u64 Str8CountOccurance(str8 str, str8 needle, StrMatchFlags matchFlags);
str8 Str8FromU8Array(U8Array arr);

str8 Str8Lower(Arena *arena, str8 str);

str8 Str8TrimStart(str8 str);
str8 Str8TrimEnd(str8 str);
str8 Str8Trim(str8 str);
str8 Str8ChopPast(str8 str, str8 past, StrMatchFlags flags);
str8 Str8ChopPastLastSlash(str8 str);
str8 Str8ChopBefore(str8 str, str8 before, StrMatchFlags flags);

// conversions
metagen_introspect()
BASE_CREATE_LL_DECLS(U16List, u16)
BASE_CREATE_LL_DECLS(U8List, u8)

typedef struct DecodeCodePointInfo
{
    u32 codepoint;
    u64 advance;
}DecodeCodePointInfo;

DecodeCodePointInfo DecodeCodepointFromUtf8(u8 *bytes, u64 remainingLen);
DecodeCodePointInfo DecodeCodepointFromUtf16(u16 *doubles, u64 remainingLen);

// outbuf should be an array of 2 u16s
u32 baseStringsUtf16FromCodepoint(u32 codepoint, u16 outBuf[2]);

// outbuf should be an array of 4 u8s
u32 baseStringsUtf8FromCodepoint(u32 codepoint, u8 outBuf[4]);

str8 Str8FromFromStr16(Arena *arena, str16 str);
str16 Str16FromFromStr8(Arena *arena, str8 str);

u64 U64FromStr8Ex(str8 str, i64 *len);
u64 U64FromStr8(str8 str);
i64 I64FromStr8Ex(str8 str, i64 *len);
i64 I64FromStr8(str8 str);
bool U64TryFromStr8(str8 str, u64 *num);
bool I64TryFromStr8(str8 str, i64 *num);
f64 F64FromStr8Ex(str8 str, i64 *len);
f64 F64FromStr8(str8 str);
bool F64TryFromStr8(str8 str, f64 *num);


void StrRegexDump(StrRegex regex);
StrRegexMatchResult Str8RegexMatchFromStart(StrRegex regex, str8 str);
StrRegexMatchResult Str8RegexMatch(StrRegex regex, str8 str);
StrRegexMatchResult Str8RegexMatchFromStr8(str8 pattern, str8 str);
StrRegex Str8RegexCompile(Arena *arena, str8 pattern);
#include "baseStrings.gen.h"
#endif