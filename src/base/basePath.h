#ifndef BASE_PATH_H
#define BASE_PATH_H

#include "base/baseCore.h"
#include "base/baseStrings.h"
#include "base/baseMemory.h"
#include "base/baseThreads.h"

metagen_introspect()
typedef struct Path
{
    Str8List directories;
    str8 filename;
    str8 extention;
}Path;

Path PathPushFromStr8(Arena *arena, str8 path);
str8 Str8PushFromPath(Arena *arena, Path path);

#endif