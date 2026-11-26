/*********************************************************************
 * Generated File
 * Input: './base/base/baseCoreTypes.h'
 * Date-Time: 24/11/2026 - 02:09
 ********************************************************************/
#include "baseCoreTypes.gen.h"
StructTypeMembArray gstr8MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("data"), .flags = 0, .index = 0, .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(str8, data), .offset = BASE_OFFSETOF(str8, data), .rootOffset = BASE_OFFSETOF(str8, data), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("len"), .flags = 0, .index = 1, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(str8, len), .offset = BASE_OFFSETOF(str8, len), .rootOffset = BASE_OFFSETOF(str8, len), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gstr8StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("str8"), 
   .membs=&gstr8MembDefsTable, 
   .typeid=TYPE_str8, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gstr8TypeInfo = 
{
   .kind=TYPE_str8, 
   .structunion=&gstr8StructInfo, 
   .size=sizeof(str8), 
   .align=BASE_ALIGNOF(str8), 
   .isStructUnion = true, 
};
StructTypeMembArray gDateTimeMembDefsTable = 
{
   .len=8, 
   .data=(StructTypeMemb[8])
   {
       {.name = STR8_LIT_COMP_CONST("year"), .flags = 0, .index = 0, .type = &gu16TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, year), .offset = BASE_OFFSETOF(DateTime, year), .rootOffset = BASE_OFFSETOF(DateTime, year), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("month"), .flags = 0, .index = 1, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, month), .offset = BASE_OFFSETOF(DateTime, month), .rootOffset = BASE_OFFSETOF(DateTime, month), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("dayOfWeek"), .flags = 0, .index = 2, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, dayOfWeek), .offset = BASE_OFFSETOF(DateTime, dayOfWeek), .rootOffset = BASE_OFFSETOF(DateTime, dayOfWeek), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("day"), .flags = 0, .index = 3, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, day), .offset = BASE_OFFSETOF(DateTime, day), .rootOffset = BASE_OFFSETOF(DateTime, day), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("hour"), .flags = 0, .index = 4, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, hour), .offset = BASE_OFFSETOF(DateTime, hour), .rootOffset = BASE_OFFSETOF(DateTime, hour), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("min"), .flags = 0, .index = 5, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, min), .offset = BASE_OFFSETOF(DateTime, min), .rootOffset = BASE_OFFSETOF(DateTime, min), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("sec"), .flags = 0, .index = 6, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, sec), .offset = BASE_OFFSETOF(DateTime, sec), .rootOffset = BASE_OFFSETOF(DateTime, sec), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("milli"), .flags = 0, .index = 7, .type = &gu16TypeInfo, .size = BASE_MEMBER_SIZEOF(DateTime, milli), .offset = BASE_OFFSETOF(DateTime, milli), .rootOffset = BASE_OFFSETOF(DateTime, milli), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gDateTimeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("DateTime"), 
   .membs=&gDateTimeMembDefsTable, 
   .typeid=TYPE_DateTime, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gDateTimeTypeInfo = 
{
   .kind=TYPE_DateTime, 
   .structunion=&gDateTimeStructInfo, 
   .size=sizeof(DateTime), 
   .align=BASE_ALIGNOF(DateTime), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion1MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("low"), .flags = 12, .index = 0, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion1, low), .offset = BASE_OFFSETOF(__anonStructUnion1, low), .rootOffset = BASE_OFFSETOF(U16, low), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("high"), .flags = 12, .index = 1, .type = &gu8TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion1, high), .offset = BASE_OFFSETOF(__anonStructUnion1, high), .rootOffset = BASE_OFFSETOF(U16, high), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion1StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion1MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 0, 
   .flags = 0, 
   .root = &gU16TypeInfo,
   .parent = &g__anonStructUnion0TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(U16, low),
};
TypeInfo g__anonStructUnion1TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion1StructInfo, 
   .size=sizeof(__anonStructUnion1), 
   .align=BASE_ALIGNOF(__anonStructUnion1), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion0MembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gu16TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion0, i), .offset = BASE_OFFSETOF(__anonStructUnion0, i), .rootOffset = BASE_OFFSETOF(U16, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gu8TypeInfo, .array.size = 2, .size = BASE_MEMBER_SIZEOF(U16, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion0, v), .offset = BASE_OFFSETOF(__anonStructUnion0, v), .rootOffset = BASE_OFFSETOF(U16, v), .def = STR8_LIT_COMP_CONST(""), }, 
       {.flags = 12, .index = 2, .type = &g__anonStructUnion1TypeInfo, .size = sizeof(__anonStructUnion1), .offset = BASE_OFFSETOF(__anonStructUnion0, low), .rootOffset = BASE_OFFSETOF(U16, low), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion0StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion0MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gU16TypeInfo,
   .parent = &gU16TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(U16, i),
};
TypeInfo g__anonStructUnion0TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion0StructInfo, 
   .size=sizeof(__anonStructUnion0), 
   .align=BASE_ALIGNOF(__anonStructUnion0), 
   .isStructUnion = true, 
};
StructTypeMembArray gU16MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion0TypeInfo, .size = sizeof(__anonStructUnion0), .offset = BASE_OFFSETOF(U16, i), .rootOffset = BASE_OFFSETOF(U16, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gU16StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U16"), 
   .membs=&gU16MembDefsTable, 
   .typeid=TYPE_U16, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gU16TypeInfo = 
{
   .kind=TYPE_U16, 
   .structunion=&gU16StructInfo, 
   .size=sizeof(U16), 
   .align=BASE_ALIGNOF(U16), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion3MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("low"), .flags = 12, .index = 0, .type = &gi8TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion3, low), .offset = BASE_OFFSETOF(__anonStructUnion3, low), .rootOffset = BASE_OFFSETOF(I16, low), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("high"), .flags = 12, .index = 1, .type = &gi8TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion3, high), .offset = BASE_OFFSETOF(__anonStructUnion3, high), .rootOffset = BASE_OFFSETOF(I16, high), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion3StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion3MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 0, 
   .flags = 0, 
   .root = &gI16TypeInfo,
   .parent = &g__anonStructUnion2TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(I16, low),
};
TypeInfo g__anonStructUnion3TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion3StructInfo, 
   .size=sizeof(__anonStructUnion3), 
   .align=BASE_ALIGNOF(__anonStructUnion3), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion2MembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gi16TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion2, i), .offset = BASE_OFFSETOF(__anonStructUnion2, i), .rootOffset = BASE_OFFSETOF(I16, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gi8TypeInfo, .array.size = 2, .size = BASE_MEMBER_SIZEOF(I16, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion2, v), .offset = BASE_OFFSETOF(__anonStructUnion2, v), .rootOffset = BASE_OFFSETOF(I16, v), .def = STR8_LIT_COMP_CONST(""), }, 
       {.flags = 12, .index = 2, .type = &g__anonStructUnion3TypeInfo, .size = sizeof(__anonStructUnion3), .offset = BASE_OFFSETOF(__anonStructUnion2, low), .rootOffset = BASE_OFFSETOF(I16, low), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion2StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion2MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gI16TypeInfo,
   .parent = &gI16TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(I16, i),
};
TypeInfo g__anonStructUnion2TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion2StructInfo, 
   .size=sizeof(__anonStructUnion2), 
   .align=BASE_ALIGNOF(__anonStructUnion2), 
   .isStructUnion = true, 
};
StructTypeMembArray gI16MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion2TypeInfo, .size = sizeof(__anonStructUnion2), .offset = BASE_OFFSETOF(I16, i), .rootOffset = BASE_OFFSETOF(I16, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gI16StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("I16"), 
   .membs=&gI16MembDefsTable, 
   .typeid=TYPE_I16, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gI16TypeInfo = 
{
   .kind=TYPE_I16, 
   .structunion=&gI16StructInfo, 
   .size=sizeof(I16), 
   .align=BASE_ALIGNOF(I16), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion4MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gu32TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion4, i), .offset = BASE_OFFSETOF(__anonStructUnion4, i), .rootOffset = BASE_OFFSETOF(U32, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gu8TypeInfo, .array.size = sizeof(u32), .size = BASE_MEMBER_SIZEOF(U32, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion4, v), .offset = BASE_OFFSETOF(__anonStructUnion4, v), .rootOffset = BASE_OFFSETOF(U32, v), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion4StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion4MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gU32TypeInfo,
   .parent = &gU32TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(U32, i),
};
TypeInfo g__anonStructUnion4TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion4StructInfo, 
   .size=sizeof(__anonStructUnion4), 
   .align=BASE_ALIGNOF(__anonStructUnion4), 
   .isStructUnion = true, 
};
StructTypeMembArray gU32MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion4TypeInfo, .size = sizeof(__anonStructUnion4), .offset = BASE_OFFSETOF(U32, i), .rootOffset = BASE_OFFSETOF(U32, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gU32StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U32"), 
   .membs=&gU32MembDefsTable, 
   .typeid=TYPE_U32, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gU32TypeInfo = 
{
   .kind=TYPE_U32, 
   .structunion=&gU32StructInfo, 
   .size=sizeof(U32), 
   .align=BASE_ALIGNOF(U32), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion5MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gi32TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion5, i), .offset = BASE_OFFSETOF(__anonStructUnion5, i), .rootOffset = BASE_OFFSETOF(I32, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gi8TypeInfo, .array.size = sizeof(i32), .size = BASE_MEMBER_SIZEOF(I32, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion5, v), .offset = BASE_OFFSETOF(__anonStructUnion5, v), .rootOffset = BASE_OFFSETOF(I32, v), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion5StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion5MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gI32TypeInfo,
   .parent = &gI32TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(I32, i),
};
TypeInfo g__anonStructUnion5TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion5StructInfo, 
   .size=sizeof(__anonStructUnion5), 
   .align=BASE_ALIGNOF(__anonStructUnion5), 
   .isStructUnion = true, 
};
StructTypeMembArray gI32MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion5TypeInfo, .size = sizeof(__anonStructUnion5), .offset = BASE_OFFSETOF(I32, i), .rootOffset = BASE_OFFSETOF(I32, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gI32StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("I32"), 
   .membs=&gI32MembDefsTable, 
   .typeid=TYPE_I32, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gI32TypeInfo = 
{
   .kind=TYPE_I32, 
   .structunion=&gI32StructInfo, 
   .size=sizeof(I32), 
   .align=BASE_ALIGNOF(I32), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion6MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion6, i), .offset = BASE_OFFSETOF(__anonStructUnion6, i), .rootOffset = BASE_OFFSETOF(U64, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gu8TypeInfo, .array.size = sizeof(u64), .size = BASE_MEMBER_SIZEOF(U64, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion6, v), .offset = BASE_OFFSETOF(__anonStructUnion6, v), .rootOffset = BASE_OFFSETOF(U64, v), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion6StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion6MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gU64TypeInfo,
   .parent = &gU64TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(U64, i),
};
TypeInfo g__anonStructUnion6TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion6StructInfo, 
   .size=sizeof(__anonStructUnion6), 
   .align=BASE_ALIGNOF(__anonStructUnion6), 
   .isStructUnion = true, 
};
StructTypeMembArray gU64MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion6TypeInfo, .size = sizeof(__anonStructUnion6), .offset = BASE_OFFSETOF(U64, i), .rootOffset = BASE_OFFSETOF(U64, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gU64StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U64"), 
   .membs=&gU64MembDefsTable, 
   .typeid=TYPE_U64, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gU64TypeInfo = 
{
   .kind=TYPE_U64, 
   .structunion=&gU64StructInfo, 
   .size=sizeof(U64), 
   .align=BASE_ALIGNOF(U64), 
   .isStructUnion = true, 
};
StructTypeMembArray g__anonStructUnion7MembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("i"), .flags = 12, .index = 0, .type = &gi64TypeInfo, .size = BASE_MEMBER_SIZEOF(__anonStructUnion7, i), .offset = BASE_OFFSETOF(__anonStructUnion7, i), .rootOffset = BASE_OFFSETOF(I64, i), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("v"), .flags = 12, .index = 1, .type = &(TypeInfo){.kind = TYPE_ARRAY, .array.base = &gi8TypeInfo, .array.size = sizeof(i64), .size = BASE_MEMBER_SIZEOF(I64, v)}, .size = BASE_MEMBER_SIZEOF(__anonStructUnion7, v), .offset = BASE_OFFSETOF(__anonStructUnion7, v), .rootOffset = BASE_OFFSETOF(I64, v), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType g__anonStructUnion7StructInfo = 
{
   .name=STR8_LIT_COMP_CONST(""), 
   .membs=&g__anonStructUnion7MembDefsTable, 
   .typeid=TYPE_ANONSTRUCTUNION, 
   .isUnion = 1, 
   .flags = 0, 
   .root = &gI64TypeInfo,
   .parent = &gI64TypeInfo,
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = BASE_OFFSETOF(I64, i),
};
TypeInfo g__anonStructUnion7TypeInfo = 
{
   .kind=TYPE_ANONSTRUCTUNION, 
   .structunion=&g__anonStructUnion7StructInfo, 
   .size=sizeof(__anonStructUnion7), 
   .align=BASE_ALIGNOF(__anonStructUnion7), 
   .isStructUnion = true, 
};
StructTypeMembArray gI64MembDefsTable = 
{
   .len=1, 
   .data=(StructTypeMemb[1])
   {
       {.flags = 0, .index = 0, .type = &g__anonStructUnion7TypeInfo, .size = sizeof(__anonStructUnion7), .offset = BASE_OFFSETOF(I64, i), .rootOffset = BASE_OFFSETOF(I64, i), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gI64StructInfo = 
{
   .name=STR8_LIT_COMP_CONST("I64"), 
   .membs=&gI64MembDefsTable, 
   .typeid=TYPE_I64, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gI64TypeInfo = 
{
   .kind=TYPE_I64, 
   .structunion=&gI64StructInfo, 
   .size=sizeof(I64), 
   .align=BASE_ALIGNOF(I64), 
   .isStructUnion = true, 
};
