#include "osCore.h"

#if OS_WIN32
#include "win32/osCoreWin32.c"
#elif OS_LINUX == 1
#include "linux/osCoreLinux.c"
#else
#error Platform not defined
#endif

BASE_CREATE_EFFICIENT_LL_DEFS(OSHandleList, OSHandle)

u64 gOSPerformanceFreq = 0;
OSState *gOSState = null;

OSState *OSGetState(void)
{
    return gOSState;
}

bool OSHandleEquals(OSHandle a, OSHandle b)
{
    return a._u64 == b._u64;
}

u64 OSGetPerformanceFrequency(void)
{
    return gOSPerformanceFreq;
}
f64 OSConvertPerformanceCounterToMillisecondsF64(u64 counter)
{
    return ((f64)counter * 1000.0) / (f64)gOSPerformanceFreq;
}

bool OSFileWriteAll(str8 path, U8Array bytes, bool createLeadingDir, bool overwrite)
{
    OSHandle handle = OSFileOpen(path, createLeadingDir, OS_FILEACCESS_WRITE, (overwrite) ? OS_FILECREATION_CREATE_OVERRITE : OS_FILECREATION_CREATE_NEW);
    OSFileWrite(handle, bytes.data, bytes.len);
    OSFileClose(handle);
    return handle._u64 != 0;
}
bool OSFileWriteAllStr8(str8 path, str8 str, bool createLeadingDir, bool overwrite)
{
    return OSFileWriteAll(path, (U8Array){.data = str.data, .len = str.len}, createLeadingDir, overwrite);
}

void OSPathSetAttribute(str8 path, OSFileAttributeFlags flags, bool recursive)
{
    if (OSPathIsDirectory(path))
    {
        ArenaTemp temp = baseTempBegin(null, 0);
        BASE_LIST_FOREACH(Str8ListNode, file, OSGetFilePaths(temp.arena, path, STR8("*"), recursive))
        {
            OSFileSetAttributesFromPath(file->val, flags);
        }

        baseTempEnd(temp);
    }
    else
    {
        OSFileSetAttributesFromPath(path, flags);
    }
}

Str8List OSGetFilePaths(Arena *arena, str8 dir, str8 pattern, bool recursive)
{
    Str8List ret = {0};

#if OS_WIN32 == 1
    str8 searchPath = (recursive) ? Str8PushPrintf( arena, "%S\\*", dir) : Str8PushPrintf( arena, "%S\\%S", dir, pattern);
#elif OS_LINUX == 1
    str8 searchPath = dir;
#endif

    OSFileFindIter *findIter = OSFindFileBegin(arena, searchPath, null);
    for(OSFileInfo fileInfo = {0}; OSFindFileNext(arena, findIter, &fileInfo); )
    {
        if (fileInfo.attrs & OS_FILEATTR_DIR)
        {
            if (recursive)
            {
                str8 subDirPath = Str8PushPrintf( arena, "%S/%S", dir, fileInfo.name);
                Str8List subDirList = OSGetFilePaths(arena, subDirPath, pattern, recursive);

                Str8ListPushListLast(arena, &ret, &subDirList);
            }
        }
        else
        {
            if (OSPathMatch(fileInfo.name, pattern))
            {
                Str8ListPushLastPrintf( arena, &ret, "%S/%S", dir, fileInfo.name);
            }
        }
    }

    OSFindFileEnd(findIter);

    return ret;
}

str8 OSGetProgramName(void)
{
    return gOSState->thisProcState.binaryName;
}