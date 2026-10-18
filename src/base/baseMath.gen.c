/*********************************************************************
 * Generated File
 * Input: 'src/base/baseMath.h'
 * Date-Time: 18/10/2026 - 03:16
 ********************************************************************/
#include "baseMath.gen.h"
StructTypeMembArray gvec2fMembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("x"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(vec2f, x), .offset = BASE_OFFSETOF(vec2f, x), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("y"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(vec2f, y), .offset = BASE_OFFSETOF(vec2f, y), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
    }
};
StructType gvec2fStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("vec2f"), 
   .membs=&gvec2fMembDefsTable, 
   .typeid=TYPE_vec2f, 
};
TypeInfo gvec2fTypeInfo = 
{
   .kind=TYPE_vec2f, 
   .structunion=&gvec2fStructInfo, 
   .size=sizeof(vec2f), 
   .align=BASE_ALIGNOF(vec2f), 
   .isStructUnion = true, 
};
StructTypeMembArray gvec2iMembDefsTable = 
{
   .len=2, 
   .data=(StructTypeMemb[2])
   {
       {.name = STR8_LIT_COMP_CONST("x"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(vec2i, x), .offset = BASE_OFFSETOF(vec2i, x), .note = STR8_LIT_COMP_CONST(""), .type = &gi64TypeInfo},
       {.name = STR8_LIT_COMP_CONST("y"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(vec2i, y), .offset = BASE_OFFSETOF(vec2i, y), .note = STR8_LIT_COMP_CONST(""), .type = &gi64TypeInfo},
    }
};
StructType gvec2iStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("vec2i"), 
   .membs=&gvec2iMembDefsTable, 
   .typeid=TYPE_vec2i, 
};
TypeInfo gvec2iTypeInfo = 
{
   .kind=TYPE_vec2i, 
   .structunion=&gvec2iStructInfo, 
   .size=sizeof(vec2i), 
   .align=BASE_ALIGNOF(vec2i), 
   .isStructUnion = true, 
};
StructTypeMembArray gvec3fMembDefsTable = 
{
   .len=3, 
   .data=(StructTypeMemb[3])
   {
       {.name = STR8_LIT_COMP_CONST("x"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(vec3f, x), .offset = BASE_OFFSETOF(vec3f, x), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("y"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(vec3f, y), .offset = BASE_OFFSETOF(vec3f, y), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("z"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(vec3f, z), .offset = BASE_OFFSETOF(vec3f, z), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
    }
};
StructType gvec3fStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("vec3f"), 
   .membs=&gvec3fMembDefsTable, 
   .typeid=TYPE_vec3f, 
};
TypeInfo gvec3fTypeInfo = 
{
   .kind=TYPE_vec3f, 
   .structunion=&gvec3fStructInfo, 
   .size=sizeof(vec3f), 
   .align=BASE_ALIGNOF(vec3f), 
   .isStructUnion = true, 
};
StructTypeMembArray grange3fMembDefsTable = 
{
   .len=10, 
   .data=(StructTypeMemb[10])
   {
       {.name = STR8_LIT_COMP_CONST("start"), .flags = 0, .index = 0, .size = BASE_MEMBER_SIZEOF(range3f, start), .offset = BASE_OFFSETOF(range3f, start), .note = STR8_LIT_COMP_CONST(""), .type = &gvec3fTypeInfo},
       {.name = STR8_LIT_COMP_CONST("end"), .flags = 0, .index = 1, .size = BASE_MEMBER_SIZEOF(range3f, end), .offset = BASE_OFFSETOF(range3f, end), .note = STR8_LIT_COMP_CONST(""), .type = &gvec3fTypeInfo},
       {.name = STR8_LIT_COMP_CONST("min"), .flags = 0, .index = 2, .size = BASE_MEMBER_SIZEOF(range3f, min), .offset = BASE_OFFSETOF(range3f, min), .note = STR8_LIT_COMP_CONST(""), .type = &gvec3fTypeInfo},
       {.name = STR8_LIT_COMP_CONST("max"), .flags = 0, .index = 3, .size = BASE_MEMBER_SIZEOF(range3f, max), .offset = BASE_OFFSETOF(range3f, max), .note = STR8_LIT_COMP_CONST(""), .type = &gvec3fTypeInfo},
       {.name = STR8_LIT_COMP_CONST("x0"), .flags = 0, .index = 4, .size = BASE_MEMBER_SIZEOF(range3f, x0), .offset = BASE_OFFSETOF(range3f, x0), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("y0"), .flags = 0, .index = 5, .size = BASE_MEMBER_SIZEOF(range3f, y0), .offset = BASE_OFFSETOF(range3f, y0), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("z0"), .flags = 0, .index = 6, .size = BASE_MEMBER_SIZEOF(range3f, z0), .offset = BASE_OFFSETOF(range3f, z0), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("x1"), .flags = 0, .index = 7, .size = BASE_MEMBER_SIZEOF(range3f, x1), .offset = BASE_OFFSETOF(range3f, x1), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("y1"), .flags = 0, .index = 8, .size = BASE_MEMBER_SIZEOF(range3f, y1), .offset = BASE_OFFSETOF(range3f, y1), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
       {.name = STR8_LIT_COMP_CONST("z1"), .flags = 0, .index = 9, .size = BASE_MEMBER_SIZEOF(range3f, z1), .offset = BASE_OFFSETOF(range3f, z1), .note = STR8_LIT_COMP_CONST(""), .type = &gf32TypeInfo},
    }
};
StructType grange3fStructInfo = 
{
   .name=STR8_LIT_COMP_CONST("range3f"), 
   .membs=&grange3fMembDefsTable, 
   .typeid=TYPE_range3f, 
};
TypeInfo grange3fTypeInfo = 
{
   .kind=TYPE_range3f, 
   .structunion=&grange3fStructInfo, 
   .size=sizeof(range3f), 
   .align=BASE_ALIGNOF(range3f), 
   .isStructUnion = true, 
};
