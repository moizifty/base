/*********************************************************************
 * Generated File
 * Input: 'src/base/baseCoreTypes.h'
 * Date-Time: 18/10/2026 - 03:16
 ********************************************************************/
#include "baseCoreTypes.gen.h"
StructTypeMembArray gDateTimeMembDefsTable = 
{
   .len=8, 
   .data=(StructTypeMemb[8])
   {
       {.name = STR8_LIT_COMP_CONST("year"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(DateTime, year), .offset = BASE_OFFSETOF(DateTime, year), .note = STR8_LIT_COMP_CONST(""), .type = &gu16TypeInfo},
       {.name = STR8_LIT_COMP_CONST("month"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(DateTime, month), .offset = BASE_OFFSETOF(DateTime, month), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("dayOfWeek"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(DateTime, dayOfWeek), .offset = BASE_OFFSETOF(DateTime, dayOfWeek), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("day"), .flags = 0, .index = 3, .size = BASE_MEMBER_SIZEOF(DateTime, day), .offset = BASE_OFFSETOF(DateTime, day), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("hour"), .flags = 0, .index = 4, .size = BASE_MEMBER_SIZEOF(DateTime, hour), .offset = BASE_OFFSETOF(DateTime, hour), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("min"), .flags = 0, .index = 5, .size = BASE_MEMBER_SIZEOF(DateTime, min), .offset = BASE_OFFSETOF(DateTime, min), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("sec"), .flags = 0, .index = 6, .size = BASE_MEMBER_SIZEOF(DateTime, sec), .offset = BASE_OFFSETOF(DateTime, sec), .note = STR8_LIT_COMP_CONST(""), .type = &gu8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("milli"), .flags = 0, .index = 7, .size = BASE_MEMBER_SIZEOF(DateTime, milli), .offset = BASE_OFFSETOF(DateTime, milli), .note = STR8_LIT_COMP_CONST(""), .type = &gu16TypeInfo},
    }
};
StructType gDateTimeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("DateTime"), 
   .membs=&gDateTimeMembDefsTable, 
   .typeid=TYPE_DateTime, 
};
TypeInfo gDateTimeTypeInfo = 
{
   .kind=TYPE_DateTime, 
   .structunion=&gDateTimeStructInfo, 
   .size=sizeof(DateTime), 
   .align=BASE_ALIGNOF(DateTime), 
   .isStructUnion = true, 
};
