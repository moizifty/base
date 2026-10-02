/**********************************************************************/
// GENERATED FILE
// Date-Time: 9/8/2026 - 13:25
/**********************************************************************/

extern StructTypeMembArray gDateTimeMembDefsTable;
extern StructTypeMembArray gvec2fMembDefsTable;
extern StructTypeMembArray gvec2iMembDefsTable;
extern StructTypeMembArray gvec3fMembDefsTable;
extern StructTypeMembArray grange3fMembDefsTable;
#define TYPE_DateTime (TYPE_CUSTOM_BEGIN + 0)
#define TYPE_vec2f (TYPE_CUSTOM_BEGIN + 1)
#define TYPE_vec2i (TYPE_CUSTOM_BEGIN + 2)
#define TYPE_vec3f (TYPE_CUSTOM_BEGIN + 3)
#define TYPE_range3f (TYPE_CUSTOM_BEGIN + 4)
#define METAGEN_PRINT_MEMB_CUSTOM \
         case TYPE_DateTime: Str8ListPushLast(arena, list, StructToStr8(arena, (Any){.data = ((u8*)(member) + (size*i)), .info = gDateTimeStructInfo})); break;\
         case TYPE_vec2f: Str8ListPushLast(arena, list, StructToStr8(arena, (Any){.data = ((u8*)(member) + (size*i)), .info = gvec2fStructInfo})); break;\
         case TYPE_vec2i: Str8ListPushLast(arena, list, StructToStr8(arena, (Any){.data = ((u8*)(member) + (size*i)), .info = gvec2iStructInfo})); break;\
         case TYPE_vec3f: Str8ListPushLast(arena, list, StructToStr8(arena, (Any){.data = ((u8*)(member) + (size*i)), .info = gvec3fStructInfo})); break;\
         case TYPE_range3f: Str8ListPushLast(arena, list, StructToStr8(arena, (Any){.data = ((u8*)(member) + (size*i)), .info = grange3fStructInfo})); break;\
