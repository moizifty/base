/**********************************************************************/
// GENERATED FILE
// Input: .\src\base\baseMath.h
// Date-Time: 23/6/2026 - 20:55
/**********************************************************************/

#include "baseMath.gen.h"

StructTypeMembArray gvec2fMembDefsTable=
{
	.data=(StructTypeMemb[2])
	{
		{.name = STR8_LIT_COMP_CONST("x"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("y"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=4,},
	},
	.len=2,
};
StructType gvec2fStructInfo=
{
   .name=STR8_LIT_COMP_CONST("vec2f"),
   .typeid=TYPE_vec2f,
   .size=8,
   .align=4,
   .membs=&gvec2fMembDefsTable,
};
StructTypeMembArray gvec2iMembDefsTable=
{
	.data=(StructTypeMemb[2])
	{
		{.name = STR8_LIT_COMP_CONST("x"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_i64, .size=8, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("y"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_i64, .size=8, .offset=8,},
	},
	.len=2,
};
StructType gvec2iStructInfo=
{
   .name=STR8_LIT_COMP_CONST("vec2i"),
   .typeid=TYPE_vec2i,
   .size=16,
   .align=8,
   .membs=&gvec2iMembDefsTable,
};
StructTypeMembArray gvec3fMembDefsTable=
{
	.data=(StructTypeMemb[3])
	{
		{.name = STR8_LIT_COMP_CONST("x"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("y"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=4,},
		{.name = STR8_LIT_COMP_CONST("z"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=8,},
	},
	.len=3,
};
StructType gvec3fStructInfo=
{
   .name=STR8_LIT_COMP_CONST("vec3f"),
   .typeid=TYPE_vec3f,
   .size=12,
   .align=4,
   .membs=&gvec3fMembDefsTable,
};
StructTypeMembArray grange3fMembDefsTable=
{
	.data=(StructTypeMemb[10])
	{
		{.name = STR8_LIT_COMP_CONST("start"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_vec3f, .size=12, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("end"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_vec3f, .size=12, .offset=12,},
		{.name = STR8_LIT_COMP_CONST("min"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_vec3f, .size=12, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("max"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_vec3f, .size=12, .offset=12,},
		{.name = STR8_LIT_COMP_CONST("x0"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=0,},
		{.name = STR8_LIT_COMP_CONST("y0"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=4,},
		{.name = STR8_LIT_COMP_CONST("z0"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=8,},
		{.name = STR8_LIT_COMP_CONST("x1"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=12,},
		{.name = STR8_LIT_COMP_CONST("y1"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=16,},
		{.name = STR8_LIT_COMP_CONST("z1"), .note = STR8_LIT_COMP_CONST(""), .type = TYPE_f32, .size=4, .offset=20,},
	},
	.len=10,
};
StructType grange3fStructInfo=
{
   .name=STR8_LIT_COMP_CONST("range3f"),
   .typeid=TYPE_range3f,
   .size=24,
   .align=4,
   .membs=&grange3fMembDefsTable,
};
