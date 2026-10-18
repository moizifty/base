/*********************************************************************
 * Generated File
 * Input: 'src/base/basePath.h'
 * Date-Time: 18/10/2026 - 03:16
 ********************************************************************/
#include "basePath.gen.h"
StructTypeMembArray gPathMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("directories"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(Path, directories), .offset = BASE_OFFSETOF(Path, directories), .note = STR8_LIT_COMP_CONST(""), .type = &gStr8ListTypeInfo},
       {.name = STR8_LIT_COMP_CONST("filename"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(Path, filename), .offset = BASE_OFFSETOF(Path, filename), .note = STR8_LIT_COMP_CONST(""), .type = &gstr8TypeInfo},
       {.name = STR8_LIT_COMP_CONST("extention"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(Path, extention), .offset = BASE_OFFSETOF(Path, extention), .note = STR8_LIT_COMP_CONST(""), .type = &gstr8TypeInfo},
    }
};
StructType gPathStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Path"), 
   .membs=&gPathMembDefsTable, 
   .typeid=TYPE_Path, 
};
TypeInfo gPathTypeInfo = 
{
   .kind=TYPE_Path, 
   .structunion=&gPathStructInfo, 
   .size=sizeof(Path), 
   .align=BASE_ALIGNOF(Path), 
   .isStructUnion = true, 
};
