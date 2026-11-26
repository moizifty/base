/*********************************************************************
 * Generated File
 * Input: './base/base/baseStrings.h'
 * Date-Time: 24/11/2026 - 02:09
 ********************************************************************/
#include "baseStrings.gen.h"
StructTypeMembArray gStr8ListNodeMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("next"), .flags = 0, .index = 0, .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gStr8ListNodeTypeInfo, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(Str8ListNode, next), .offset = BASE_OFFSETOF(Str8ListNode, next), .rootOffset = BASE_OFFSETOF(Str8ListNode, next), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("prev"), .flags = 0, .index = 1, .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(Str8ListNode, prev), .offset = BASE_OFFSETOF(Str8ListNode, prev), .rootOffset = BASE_OFFSETOF(Str8ListNode, prev), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("val"), .flags = 0, .index = 2, .type = &gstr8TypeInfo, .size = BASE_MEMBER_SIZEOF(Str8ListNode, val), .offset = BASE_OFFSETOF(Str8ListNode, val), .rootOffset = BASE_OFFSETOF(Str8ListNode, val), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gStr8ListNodeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Str8ListNode"), 
   .membs=&gStr8ListNodeMembDefsTable, 
   .typeid=TYPE_Str8ListNode, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gStr8ListNodeTypeInfo = 
{
   .kind=TYPE_Str8ListNode, 
   .structunion=&gStr8ListNodeStructInfo, 
   .size=sizeof(Str8ListNode), 
   .align=BASE_ALIGNOF(Str8ListNode), 
   .isStructUnion = true, 
};
StructTypeMembArray gStr8ListMembDefsTable = 
{
   .len=5, 
   .data=(StructTypeMemb[5])
   {
       {.name = STR8_LIT_COMP_CONST("first"), .flags = 0, .index = 0, .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gStr8ListNodeTypeInfo, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(Str8List, first), .offset = BASE_OFFSETOF(Str8List, first), .rootOffset = BASE_OFFSETOF(Str8List, first), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("last"), .flags = 0, .index = 1, .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(Str8List, last), .offset = BASE_OFFSETOF(Str8List, last), .rootOffset = BASE_OFFSETOF(Str8List, last), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("len"), .flags = 0, .index = 2, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(Str8List, len), .offset = BASE_OFFSETOF(Str8List, len), .rootOffset = BASE_OFFSETOF(Str8List, len), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("totalSize"), .flags = 0, .index = 3, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(Str8List, totalSize), .offset = BASE_OFFSETOF(Str8List, totalSize), .rootOffset = BASE_OFFSETOF(Str8List, totalSize), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("totalBytes"), .flags = 0, .index = 4, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(Str8List, totalBytes), .offset = BASE_OFFSETOF(Str8List, totalBytes), .rootOffset = BASE_OFFSETOF(Str8List, totalBytes), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gStr8ListStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Str8List"), 
   .membs=&gStr8ListMembDefsTable, 
   .typeid=TYPE_Str8List, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gStr8ListTypeInfo = 
{
   .kind=TYPE_Str8List, 
   .structunion=&gStr8ListStructInfo, 
   .size=sizeof(Str8List), 
   .align=BASE_ALIGNOF(Str8List), 
   .isStructUnion = true, 
};
StructTypeMembArray gU16ListMembDefsTable = 
{
   .len=4, 
   .data=(StructTypeMemb[4])
   {
       {.name = STR8_LIT_COMP_CONST("first"), .flags = 0, .index = 0, .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gU16ListNodeTypeInfo, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(U16List, first), .offset = BASE_OFFSETOF(U16List, first), .rootOffset = BASE_OFFSETOF(U16List, first), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("last"), .flags = 0, .index = 1, .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(U16List, last), .offset = BASE_OFFSETOF(U16List, last), .rootOffset = BASE_OFFSETOF(U16List, last), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("len"), .flags = 0, .index = 2, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(U16List, len), .offset = BASE_OFFSETOF(U16List, len), .rootOffset = BASE_OFFSETOF(U16List, len), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("totalSize"), .flags = 0, .index = 3, .type = &gu64TypeInfo, .size = BASE_MEMBER_SIZEOF(U16List, totalSize), .offset = BASE_OFFSETOF(U16List, totalSize), .rootOffset = BASE_OFFSETOF(U16List, totalSize), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gU16ListStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U16List"), 
   .membs=&gU16ListMembDefsTable, 
   .typeid=TYPE_U16List, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gU16ListTypeInfo = 
{
   .kind=TYPE_U16List, 
   .structunion=&gU16ListStructInfo, 
   .size=sizeof(U16List), 
   .align=BASE_ALIGNOF(U16List), 
   .isStructUnion = true, 
};
StructTypeMembArray gU16ListNodeMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("next"), .flags = 0, .index = 0, .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gU16ListNodeTypeInfo, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(U16ListNode, next), .offset = BASE_OFFSETOF(U16ListNode, next), .rootOffset = BASE_OFFSETOF(U16ListNode, next), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("prev"), .flags = 0, .index = 1, .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}, .size = BASE_MEMBER_SIZEOF(U16ListNode, prev), .offset = BASE_OFFSETOF(U16ListNode, prev), .rootOffset = BASE_OFFSETOF(U16ListNode, prev), .def = STR8_LIT_COMP_CONST(""), }, 
       {.name = STR8_LIT_COMP_CONST("val"), .flags = 0, .index = 2, .type = &gu16TypeInfo, .size = BASE_MEMBER_SIZEOF(U16ListNode, val), .offset = BASE_OFFSETOF(U16ListNode, val), .rootOffset = BASE_OFFSETOF(U16ListNode, val), .def = STR8_LIT_COMP_CONST(""), }, 
    }
};
StructType gU16ListNodeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U16ListNode"), 
   .membs=&gU16ListNodeMembDefsTable, 
   .typeid=TYPE_U16ListNode, 
   .isUnion = 0, 
   .flags = 0, 
   
   
   .anonPrefix = STR8_LIT_COMP_CONST(""),
   .anonRootOffset = 0,
};
TypeInfo gU16ListNodeTypeInfo = 
{
   .kind=TYPE_U16ListNode, 
   .structunion=&gU16ListNodeStructInfo, 
   .size=sizeof(U16ListNode), 
   .align=BASE_ALIGNOF(U16ListNode), 
   .isStructUnion = true, 
};
