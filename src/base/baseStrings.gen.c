/*********************************************************************
 * Generated File
 * Input: 'src/base/baseStrings.h'
 * Date-Time: 18/10/2026 - 03:16
 ********************************************************************/
#include "baseStrings.gen.h"
StructTypeMembArray gStr8ListNodeMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("next"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(Str8ListNode, next), .offset = BASE_OFFSETOF(Str8ListNode, next), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gStr8ListNodeTypeInfo, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("prev"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(Str8ListNode, prev), .offset = BASE_OFFSETOF(Str8ListNode, prev), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("val"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(Str8ListNode, val), .offset = BASE_OFFSETOF(Str8ListNode, val), .note = STR8_LIT_COMP_CONST(""), .type = &gstr8TypeInfo},
    }
};
StructType gStr8ListNodeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Str8ListNode"), 
   .membs=&gStr8ListNodeMembDefsTable, 
   .typeid=TYPE_Str8ListNode, 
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
       {.name = STR8_LIT_COMP_CONST("first"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(Str8List, first), .offset = BASE_OFFSETOF(Str8List, first), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gStr8ListNodeTypeInfo, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("last"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(Str8List, last), .offset = BASE_OFFSETOF(Str8List, last), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("len"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(Str8List, len), .offset = BASE_OFFSETOF(Str8List, len), .note = STR8_LIT_COMP_CONST(""), .type = &gu64TypeInfo},
       {.name = STR8_LIT_COMP_CONST("totalSize"), .flags = 0, .index = 3, .size = BASE_MEMBER_SIZEOF(Str8List, totalSize), .offset = BASE_OFFSETOF(Str8List, totalSize), .note = STR8_LIT_COMP_CONST(""), .type = &gu64TypeInfo},
       {.name = STR8_LIT_COMP_CONST("totalBytes"), .flags = 0, .index = 4, .size = BASE_MEMBER_SIZEOF(Str8List, totalBytes), .offset = BASE_OFFSETOF(Str8List, totalBytes), .note = STR8_LIT_COMP_CONST(""), .type = &gu64TypeInfo},
    }
};
StructType gStr8ListStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("Str8List"), 
   .membs=&gStr8ListMembDefsTable, 
   .typeid=TYPE_Str8List, 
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
       {.name = STR8_LIT_COMP_CONST("first"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(U16List, first), .offset = BASE_OFFSETOF(U16List, first), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gU16ListNodeTypeInfo, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("last"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(U16List, last), .offset = BASE_OFFSETOF(U16List, last), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("len"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(U16List, len), .offset = BASE_OFFSETOF(U16List, len), .note = STR8_LIT_COMP_CONST(""), .type = &gu64TypeInfo},
       {.name = STR8_LIT_COMP_CONST("totalSize"), .flags = 0, .index = 3, .size = BASE_MEMBER_SIZEOF(U16List, totalSize), .offset = BASE_OFFSETOF(U16List, totalSize), .note = STR8_LIT_COMP_CONST(""), .type = &gu64TypeInfo},
    }
};
StructType gU16ListStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U16List"), 
   .membs=&gU16ListMembDefsTable, 
   .typeid=TYPE_U16List, 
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
       {.name = STR8_LIT_COMP_CONST("next"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(U16ListNode, next), .offset = BASE_OFFSETOF(U16ListNode, next), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .ptr.base = &gU16ListNodeTypeInfo, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("prev"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(U16ListNode, prev), .offset = BASE_OFFSETOF(U16ListNode, prev), .note = STR8_LIT_COMP_CONST(""), .type = &(TypeInfo){.kind = TYPE_PTR, .size = 8, .align = 8}},
       {.name = STR8_LIT_COMP_CONST("val"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(U16ListNode, val), .offset = BASE_OFFSETOF(U16ListNode, val), .note = STR8_LIT_COMP_CONST(""), .type = &gu16TypeInfo},
    }
};
StructType gU16ListNodeStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("U16ListNode"), 
   .membs=&gU16ListNodeMembDefsTable, 
   .typeid=TYPE_U16ListNode, 
};
TypeInfo gU16ListNodeTypeInfo = 
{
   .kind=TYPE_U16ListNode, 
   .structunion=&gU16ListNodeStructInfo, 
   .size=sizeof(U16ListNode), 
   .align=BASE_ALIGNOF(U16ListNode), 
   .isStructUnion = true, 
};
