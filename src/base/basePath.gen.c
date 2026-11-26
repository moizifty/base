/*********************************************************************
 * Generated File
 * Input: './base/base/basePath.h'
 * Date-Time: 24/11/2026 - 02:09
 ********************************************************************/
#include "basePath.gen.h"
StructTypeMembArray gPathMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("directories"), .flags = 0, .index = 0, .type = &gStr8ListTypeInfo, .size = BASE_MEMBER_SIZEOF(Path, directories), .offset = BASE_OFFSETOF(Path, directories), .rootOffset = BASE_OFFSETOF(Path, directories), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("filename"), .flags = 0, .index = 1, .type = &gstr8TypeInfo, .size = BASE_MEMBER_SIZEOF(Path, filename), .offset = BASE_OFFSETOF(Path, filename), .rootOffset = BASE_OFFSETOF(Path, filename), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("extention"), .flags = 0, .index = 2, .type = &gstr8TypeInfo, .size = BASE_MEMBER_SIZEOF(Path, extention), .offset = BASE_OFFSETOF(Path, extention), .rootOffset = BASE_OFFSETOF(Path, extention), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gPathStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Path"), 
   .membs=&gPathMembDefsTable, 
   .typeid=TYPE_Path, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gPathTypeInfo = 
{
   .kind=TYPE_Path, 
   .structunion=&gPathStructInfo, 
   .size=sizeof(Path), 
   .align=BASE_ALIGNOF(Path), 
   .isStructUnion = true, 
};
