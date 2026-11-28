#include "../osCore.h"

#include "osCoreLinux.h"
#include "base/baseCore.h"
#include "base/baseCoreTypes.h"
#include "base/baseStrings.h"
#include "base/baseMemory.h"
#include "base/baseThreads.h"
#include <asm-generic/errno-base.h>
#include <bits/time.h>
#include <dirent.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <locale.h>
#include <spawn.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/sendfile.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

extern char **environ;
OSState *OSInit(Arena *arena, str8 binaryName)
{
    if (gOSState == null)
    {
        gOSState = arenaPush(arena, sizeof(OSState));
        // todo: set properly if need be
        gOSState->platformSpecific = null;
        gOSState->thisProcState = (OSProcessState)
        {
            // todo: maybe in future create a more generic
            // OSGetProcessPath, where it finds the path of any process
            // and if passed null it does this process.
            .binaryPath = OSGetProgramPath(arena),
            .binaryName = binaryName,
            .logDirPath = OSGetProgramLogsDirectory(arena),
            //.logArena = arenaAlloc(BASE_GIGABYTES(2)),
        };

        //gOSState->thisProcState.processLog = logCreate(arena);
    }
    
    return gOSState;
}

void* OSReserveMemory(u64 size)
{
    return mmap(NULL, size, PROT_NONE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
}
void OSCommitMemory(void *ptr, u64 size)
{
    mprotect(ptr, size, PROT_READ | PROT_WRITE);
}
void OSDecommitMemory(void *ptr, u64 size)
{
    madvise(ptr, size, MADV_DONTNEED);
    mprotect(ptr, size, PROT_NONE);
}
void OSFreeMemory(void *ptr, u64 size)
{
    munmap(ptr, size);
}

void OSEnableVirtualTerminalSequenceProcessing(void)
{
    // do nothing, already enabled on linux
}

str8 OSGetProgramPath(Arena *arena)
{
    str8 pathToRet = {0};
    ArenaTemp temp = baseTempBegin(&arena, 1);
    {
        str8 path = STR8_LIT("");
        int numRead = 0;
        while (!OSPathExists(path))
        {
            path = (str8){.data = arenaPushArray(temp.arena, u8, path.len + 255), .len = path.len + 255};
            numRead = readlink("/proc/self/exe", (char*)path.data, path.len);
            if (numRead != -1)
            {
                path.data[numRead] = '\0';
                path.len = numRead;
            }
        }
        
        pathToRet = Str8PushPrintf( arena, "%S", path);
    }
    baseTempEnd(temp);

    return pathToRet;
}

str8 OSGetProgramDirectory(Arena *arena)
{
    str8 ret = OSGetProgramPath(arena);
    ret = Str8ChopPastLastSlash(ret);

    return ret;
}
str8 OSGetProgramLogsDirectory(Arena *arena)
{
    str8 dir = OSGetProgramDirectory(arena);

    Str8List strs = {0};
    Str8ListPushLastPrintf( arena, &strs, "%S/%S", dir, LOG_FOLDER_NAME);

    return Str8ListJoin(arena, &strs, null);
}
u64 OSGetFileSizeFromHandle(OSHandle handle)
{
    int fd = (int)handle._u64;

    struct stat statBuf;
    fstat(fd, &statBuf);

    return statBuf.st_size;
}

bool OSPathExists(str8 path)
{
    ArenaTemp temp = baseTempBegin(null, 0);

    path = Str8PushCopy(temp.arena, path);
    struct stat statBuf;
    bool found = stat((char *)path.data, &statBuf) == 0;
    
    baseTempEnd(temp);
    return found;
}

bool OSCreateDirectory(str8 path, bool createIntermediateDirs)
{
    bool result = true;
    ArenaTemp temp = baseTempBegin(null, 0);

    str8 origPath = path;
    path = Str8PushCopy(temp.arena, path);
    
    if (createIntermediateDirs)
    {
        Str8List pathSplit = Str8Split(temp.arena, path, STR8_LIT("/"), STR_MATCHFLAGS_SLASH_INSENSITIVE, STR_SPLITFLAGS_DISCARD_EMPTY);
        path = STR8_EMPTY;
        
        BASE_LIST_FOREACH(Str8ListNode, node, pathSplit)
        {
            if (pathSplit.first == node)
            {
                if (Str8StartsWith(origPath, STR8("/"), STR_MATCHFLAGS_SLASH_INSENSITIVE))
                {
                    path = Str8PushPrintf( temp.arena, "/%S", node->val);
                }
                else
                {
                    path = node->val;
                }
            }
            else
            {
                path = Str8PushPrintf( temp.arena, "%S/%S", path, node->val);
            }

            if (mkdir((char *)path.data, S_IRWXU) != 0)
            {
                if (errno != EEXIST)
                {
                    result = false;
                    break;
                }
            }
        }

    }
    else
    {
        result = mkdir((char *)path.data, S_IRWXU) == 0;
    }

    baseTempEnd(temp);
    return result;
}

OSHandle OSFileOpen(str8 path, bool createLeadingDir, OSFileAccessFlags accessFlags, OSFileCreationKind creationKind)
{
    // handle create leading dir
    if (createLeadingDir)
    {
        if (Str8Contains(path, STR8("/"), STR_MATCHFLAGS_SLASH_INSENSITIVE))
        {
            str8 dirName = Str8ChopPastLastSlash(path);
            if (dirName.len > 0 && dirName.len < path.len && !OSPathExists(dirName))
            {
                OSCreateDirectory(dirName, true);
            }
        }
    }

    int access = 0;
    if (accessFlags & OS_FILEACCESS_READ && accessFlags & OS_FILEACCESS_WRITE)
    {
        access |= O_RDWR;
    }
    else if (accessFlags & OS_FILEACCESS_READ)
    {
        access |= O_RDONLY;
    }
    else if (accessFlags & OS_FILEACCESS_WRITE)
    {
        access |= O_WRONLY;
    }

    switch(creationKind)
    {
        case OS_FILECREATION_CREATE_NEW: access |= O_CREAT | O_EXCL; break;
        case OS_FILECREATION_CREATE_OVERRITE: access |= O_CREAT | O_TRUNC; break;
        case OS_FILECREATION_OPEN_ALWAYS: access |= O_CREAT; break;
        case OS_FILECREATION_OPEN_EXISTING: break; 
    }

    int fd = open((char *)path.data, access, S_IRWXU);
    return (OSHandle){._u64 = (u64)fd};
}

void OSFileClose(OSHandle handle)
{
    int fd = (int)handle._u64;
    close(fd);
}

u64 OSFileRead(OSHandle handle, U8Array buffer)
{
    int fd = (int)handle._u64;
    ssize_t numRead = read(fd, buffer.data, (u32)buffer.len);

    return numRead >= 0 ? numRead : 0;
}

U8Array OSFileReadAll(struct Arena *arena, OSHandle handle)
{
    ArenaTemp temp = baseTempBegin(&arena, 1);
    
    U8ChunkList chunkList = {0};

    u8 buf[255] = {0};
    ssize_t readBytes = 0;
    int fd = (int)handle._u64;

    while ((readBytes = read(fd, buf, BASE_ARRAY_SIZE(buf))) > 0)
    {
        U8ChunkListPushStr8Last(temp.arena, &chunkList, baseStr8(buf, readBytes));
    }

    U8Array final = U8ChunkListFlattenToArray(arena, &chunkList);

    baseTempEnd(temp);

    return final;
}

U8Array OSFileReadAllPath(struct Arena *arena, str8 path)
{
    int fd = open((char *)path.data, O_RDONLY);

    if (fd == -1)
    {
        return (U8Array){0};
    }

    u64 fileSize = OSGetFileSizeFromHandle((OSHandle){fd});
    u8 *data = arenaPushNoZero(arena, fileSize);
    read(fd, data, (size_t)fileSize);
    close(fd);

    return (U8Array){.data = data, .len = fileSize};
}

void OSFileWrite(OSHandle fileHandle, u8 *bytes, u64 numBytes)
{
    int handle = (int)fileHandle._u64;

    write(handle, bytes, numBytes);
}

void OSFileWriteStr8(OSHandle fileHandle, str8 str)
{
    OSFileWrite(fileHandle, str.data, str.len);
}
OSFileFindIter *OSFindFileBegin(struct Arena *arena, str8 path, OSFileFindOptionalParams *opt)
{
    BASE_UNUSED_PARAM(opt);
    
    OSFindFileIterLinux *findFileData = arenaPush(arena, sizeof(OSFindFileIterLinux));
    OSFileFindIter *findIter = (OSFileFindIter *) findFileData;

    if (path.len > 0)
    {
        findFileData->dir = opendir((const char*)path.data);
    }

    return findIter;
}
bool OSFindFileNext(struct Arena *arena, OSFileFindIter *iter, OSFileInfo *out)
{
    bool result = false;
    OSFindFileIterLinux *linuxIter = (OSFindFileIterLinux *) iter;
    if (linuxIter->dir == null)
    {
        return false;
    }
    
    while(true)
    {
        linuxIter->findData = readdir(linuxIter->dir);
        
        bool fileNameInvalid = false;

        if (linuxIter->findData)
        {
            fileNameInvalid = (linuxIter->findData->d_name[0] == '.') && 
                                (linuxIter->findData->d_name[1] == '\0' ||
                                (linuxIter->findData->d_name[1] == '.'));

            if (fileNameInvalid)
            {
                continue;
            }
            else
            {
                result = true;
            }
        }
        else
        {
            break;
        }
 
        if (!result || !fileNameInvalid)
        {
            break;
        }
    }

    if (result && linuxIter->findData != null)
    {
        out->name = Str8PushPrintf( arena, "%s", linuxIter->findData->d_name);

        if (linuxIter->findData->d_type == DT_DIR)
        {
            out->attrs = OS_FILEATTR_DIR;
        }
        else
        {
            out->attrs = OS_FILEATTR_NORMAL;
        }

        //out->attrs = OSFileAttributesFromWin32(win32Iter->findData.dwFileAttributes);
    }

    return result;
}
void OSFindFileEnd(OSFileFindIter *iter)
{
    OSFindFileIterLinux *linuxIter = (OSFindFileIterLinux *) iter;
    if (linuxIter->dir != null)
    {
        closedir(linuxIter->dir);
    }
}
bool OSPathMatch(str8 path, str8 pattern)
{
    bool result = fnmatch((const char *)pattern.data, (const char*)path.data, FNM_CASEFOLD) == 0;
    return result;
}

void OSFileSetAttributesFromPath(str8 path, OSFileAttributeFlags flags)
{
    struct stat st;
    stat((const char *)path.data, &st);

    if (flags & OS_FILEATTR_READONLY)
    {
        chmod((const char*)path.data, st.st_mode & ~(S_IWUSR | S_IWGRP | S_IWOTH));
    }
}
bool OSPathIsDirectory(str8 path)
{
    struct stat s;
    if(lstat((const char*)path.data, &s) == 0)
    {
        return S_ISDIR(s.st_mode);
    }

    return false;
}

bool OSDirectoryDelete(str8 path, bool recursive)
{
    ArenaTemp temp = baseTempBegin(null, 0);
    bool result = true;
    if (recursive)
    {
        Str8List allPaths = {0};
        typedef struct FindTask
        {
            str8 path;

            struct FindTask *next;
            struct FindTask *prev;
        }FindTask;

        FindTask initialTask = {.path = Str8PushPrintf( temp.arena, "%S", path)};

        FindTask *firstTask = &initialTask;
        FindTask *lastTask = &initialTask;

        for(FindTask *task = firstTask; task != null; task = task->next)
        {
            OSFileFindIter *iter = OSFindFileBegin(temp.arena, task->path, null);
            if (iter != null)
            {
                for(OSFileInfo fileInfo = {0}; OSFindFileNext(temp.arena, iter, &fileInfo); )
                {
                    if (fileInfo.attrs & OS_FILEATTR_DIR)
                    {
                        FindTask *t = arenaPushType(temp.arena, FindTask);
                        t->path = Str8PushPrintf( temp.arena, "%S/%S", task->path, fileInfo.name);

                        BaseDllNodePushLast(firstTask, lastTask, t);
                        Str8ListPushFirst(temp.arena, &allPaths, Str8PushPrintf( temp.arena, "%S/%S", task->path, fileInfo.name));
                    }
                    else
                    {
                        OSPathDelete(Str8PushPrintf( temp.arena, "%S/%S", task->path, fileInfo.name), false);
                    }
                }

                OSFindFileEnd(iter);
            }
        }

        BASE_LIST_FOREACH(Str8ListNode, pathNode, allPaths)
        {
            result = result && OSPathDelete(pathNode->val, recursive);
        }
    }

    result = result && (rmdir((const char *)path.data) == 0);

    baseTempEnd(temp);

    return result;
}
bool OSFileDelete(str8 path)
{
    return remove((const char *)path.data) == 0;
}
bool OSPathDelete(str8 path, bool recursive)
{
    if (OSPathIsDirectory(path))
    {
        return OSDirectoryDelete(path, recursive);
    }
    else
    {
        return OSFileDelete(path);
    }
}

bool OSDirectoryCopy(str8 path, str8 dest, bool overwrite, bool recursive)
{
    ArenaTemp temp = baseTempBegin(null, 0);

    Str8List files = OSGetFilePaths(temp.arena, path, STR8("*"), recursive);

    bool result = true;
    BASE_LIST_FOREACH(Str8ListNode, fileNode, files)
    {
        str8 newPath = Str8ReplaceStr8(temp.arena, fileNode->val, path, dest, STR_MATCHFLAGS_SLASH_INSENSITIVE | STR_MATCHFLAGS_CASE_INSENSITIVE);
        OSCreateDirectory(Str8ChopPastLastSlash(newPath), true);
        result = OSPathCopy(fileNode->val, newPath, overwrite, recursive);
        if (!result)
        {
            break;
        }
    }

    baseTempEnd(temp);
    return result;
}
bool OSFileCopy(str8 path, str8 dest, bool overwrite)
{
    if (!OSPathExists(path) || (OSPathExists(dest) && !overwrite))
    {
        return false;
    }

    ArenaTemp temp = baseTempBegin(null, 0);
    U8Array srcArray = OSFileReadAllPath(temp.arena, path);

    bool result = OSFileWriteAll(dest, srcArray, true, overwrite);

    baseTempEnd(temp);

    return result;
}
bool OSPathCopy(str8 path, str8 dest, bool overwrite, bool recursive)
{
    if (OSPathIsDirectory(path))
    {
        return OSDirectoryCopy(path, dest, overwrite, recursive);
    }
    else
    {
        return OSFileCopy(path, dest, overwrite);
    }
}

OSHandle OSProcessOpen(Arena *arena, OSProcessOpenInfo info)
{
    OSHandle handle = {0};

    ArenaTemp temp = baseTempBegin(&arena, 1);

    char *posixApp = (char*)info.app.data;
    char **posixArgs = arenaPushArray(temp.arena, char*, info.args.len + 2);
    posixArgs[0] = posixApp;

    for(u64 i = 0; i < info.args.len; i++)
    {
        posixArgs[i + 1] = arenaPushArray(temp.arena, char, info.args.data[i].len + 1);
        BASE_MEMCPY(posixArgs[i + 1], info.args.data[i].data, info.args.data[i].len);
        posixArgs[i + 1][info.args.data[i].len] = '\0';
    }

    posixArgs[info.args.len + 1] = null;
    

    char **posixEnv = null;
    if (info.env != null)
    {
        if (info.env->len != 0)
        {
            posixEnv = arenaPushArray(temp.arena, char*, info.env->len + 1);
            for(u64 i = 0; i < info.env->len; i++)
            {
                OSEnvironVar var = info.env->data[i];
                posixEnv[i] = (char*)Str8PushPrintf( temp.arena, "%S=%S", var.key, var.value).data;
            }

            posixEnv[info.env->len] = null;
        }
    }
    else
    {
        posixEnv = environ;
    }

    typedef struct FDMapping
    {
        int fd;
        OSStdio stdio;
    }FDMapping;

    FDMapping mappings[] = {{.fd = STDOUT_FILENO, .stdio = info.out}, {.fd = STDERR_FILENO, .stdio = info.err}};

    posix_spawn_file_actions_t fileActions;
    if(posix_spawn_file_actions_init(&fileActions) == 0)
    {
        posix_spawnattr_t attrs;
        if(posix_spawnattr_init(&attrs) == 0)
        {
            for (u64 i = 0; i < BASE_ARRAY_SIZE(mappings); i++)
            {
                FDMapping mapping = mappings[i];

                int givenFd = (int)mapping.stdio.handle._u64;
                switch (mapping.stdio.kind)
                {
                    case OS_STDIO_INHERIT: continue;

                    case OS_STDIO_PIPE:
                    case OS_STDIO_FILE:
                    {
                        posix_spawn_file_actions_adddup2(&fileActions, givenFd, mapping.fd);
                    }break;

                    case OS_STDIO_MERGE:
                    {
                        posix_spawn_file_actions_adddup2(&fileActions, STDOUT_FILENO, STDERR_FILENO);
                    }break;
                }
            }

            pid_t pid = 0;
            if(posix_spawnp(&pid, posixApp, &fileActions, &attrs, posixArgs, posixEnv) == 0)
            {
                OSProcessLinux *proc = arenaPushType(arena, OSProcessLinux);
                proc->pid = pid;
                proc->running = true;
                handle._u64 = (u64)proc;
            }

            posix_spawnattr_destroy(&attrs);
        }
        
        posix_spawn_file_actions_destroy(&fileActions);
    }


    baseTempEnd(temp);

    return handle;
}

void OSProcessWait(OSHandle procHandle)
{
    OSProcessLinux *proc = (OSProcessLinux *)procHandle._u64;
    if (proc->pid != 0)
    {
        int status = 0;
        waitpid(proc->pid, &status, 0);
        proc->running = false;
        proc->closed = true; //waitpid closes the handle too
    }
}

void OSProcessClose(OSHandle procHandle)
{
    OSProcessLinux *proc = (OSProcessLinux *)procHandle._u64;
    if (proc->pid != 0 && !proc->closed)
    {
        OSProcessWait(procHandle);
    }
}

OSHandle OSProcessOpenShell(struct Arena *arena, OSProcessOpenInfo info)
{
    OSProcessOpenInfo i = info;
    i.app = STR8("/bin/sh");
    i.args = ARRAY_VIEW(Str8Array, str8, STR8("-c"), info.app);

    return OSProcessOpen(arena, i);
}

OSPipe OSPipeOpen()
{
    OSPipe p = {0};
    int ends[2] = {0};

    if(pipe2(ends, O_CLOEXEC) == 0)
    {
        p.read._u64 = (u64)ends[0];
        p.write._u64 = (u64)ends[1];
    }

    return p;
}

void OSPipeCloseRead(OSPipe pipe)
{
    close((int)pipe.read._u64);
}
void OSPipeCloseWrite(OSPipe pipe)
{
    close((int)pipe.write._u64);
}
void OSPipeClose(OSPipe pipe)
{
    OSPipeCloseRead(pipe);
    OSPipeCloseWrite(pipe);
}

OSHandle OSGetCurrentThread(void)
{
    OSHandle handle = {._u64 = (u64)syscall(SYS_gettid)};

    return handle;
}
void OSSetThreadDebuggerName(OSHandle thread, str8 name)
{
    BASE_UNUSED_PARAM(thread);
    BASE_UNUSED_PARAM(name);
}

str8 OSGetEnvironmentVar(Arena *arena, str8 var)
{
    char *env = getenv((const char *)var.data);

    if (env == NULL)
    {
        return STR8_EMPTY;
    }

    return Str8PushPrintf( arena, "%s", env);
}

DateTime OSGetLocalTime(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    struct tm local;

    localtime_r(&ts.tv_sec, &local);

    return (DateTime)
    {
        .year = (u16)local.tm_year + 1900,
        .month = (u8)local.tm_mon + 1,
        .dayOfWeek = (u8)local.tm_wday + 1,
        .day = (u8)local.tm_mday,
        .hour = (u8)local.tm_hour,
        .min = (u8)local.tm_min,
        .sec = (u8)local.tm_sec,
        .milli = (u16)(ts.tv_nsec / 1000000),
    };
}
