#include "basePath.h"
#include "basePath.gen.c"

Path PathPushFromStr8(Arena *arena, str8 path)
{
    Path p = {0};

    if (!Str8IsNullOrEmpty(path))
    {
        p.directories = Str8Split(arena, path, STR8_LIT("\\"), STR_MATCHFLAGS_SLASH_INSENSITIVE, STR_SPLITFLAGS_DISCARD_EMPTY);
        p.filename = p.directories.last->val;
        if (Str8Contains(p.filename, STR8_LIT("."), 0))
        {
            p.extention = Str8ChopBefore(p.filename, STR8_LIT("."), 0);
            p.filename = Str8ChopPast(p.filename, STR8_LIT("."), 0);
        }

        if (BASE_ANY(p.directories))
        {
            Str8ListPopNodeLast(&p.directories);
        }
    }

    return p;
}

str8 Str8PushFromPath(Arena *arena, Path path)
{
    ArenaTemp temp = baseTempBegin(&arena, 1);

    str8 ret = STR8_EMPTY;

    if (!BASE_ANY(path.directories))
    {
        ret = Str8PushPrintf( arena, "%S.%S", path.filename, path.extention);
    }
    else
    {
        ret = Str8PushPrintf( arena, "%S/%S.%S", Str8ListJoin(temp.arena, &path.directories, &(Str8ListJoinParams){.sep = STR8("/")}), path.filename, path.extention);
    }

    baseTempEnd(temp);

    return ret;
}