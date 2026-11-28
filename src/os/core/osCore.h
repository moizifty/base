#ifndef OS_CORE_H
#define OS_CORE_H

#include "base/baseCore.h"
#include "base/baseCoreTypes.h"
#include "base/baseStrings.h"
#include "base/baseMath.h"

#ifndef arenaReserveImpl
#define arenaReserveImpl OSReserveMemory
#endif
#ifndef arenaCommitImpl
#define arenaCommitImpl OSCommitMemory
#endif
#ifndef arenaDecommitImpl
#define arenaDecommitImpl OSDecommitMemory
#endif
#ifndef arenaFreeImpl
#define arenaFreeImpl OSFreeMemory
#endif

#define LOG_FOLDER_NAME STR8_LIT("logs")

typedef struct OSProcessState
{
    str8 binaryPath;
    str8 binaryName;
    str8 logDirPath;
    // Arena *logArena;
    // struct Log *processLog;
}OSProcessState;

typedef struct OSStatePlatform
{
    u64 _opaque;
}OSStatePlatform;

typedef struct OSState
{
    OSProcessState thisProcState;

    OSStatePlatform *platformSpecific;
}OSState;

typedef struct OSHandle
{
    u64 _u64;
    struct OSHandle *next;
    struct OSHandle *prev;
}OSHandle;

typedef struct OSPipe
{
    OSHandle read;
    OSHandle write;
}OSPipe;

typedef enum OSFileAccessFlags
{
    OS_FILEACCESS_READ = 1 << 0,
    OS_FILEACCESS_WRITE = 1 << 1,
}OSFileAccessFlags;

typedef enum OSFileCreationKind
{
    OS_FILECREATION_CREATE_NEW,
    OS_FILECREATION_CREATE_OVERRITE,
    OS_FILECREATION_OPEN_EXISTING,
    OS_FILECREATION_OPEN_ALWAYS,
}OSFileCreationKind;

typedef enum OSFileFindType
{
    OS_FILEFIND_NONE,
}OSFileFindType;

typedef u64 OSFileAttributeFlags;
enum
{
    OS_FILEATTR_INVALID = (1<<0),
    OS_FILEATTR_DIR = (1<<1),
    OS_FILEATTR_READONLY = (1<<2),
    OS_FILEATTR_NORMAL = (1<<3),
};

typedef enum OSMemoryAccessKind
{
    OS_MEMORYACCESS_READ,
    OS_MEMORYACCESS_WRITE,
    OS_MEMORYACCESS_EXECUTE,
    OS_MEMORYACCESS_READ_WRITE_EXECUTE,
}OSMemoryAccessKind;

typedef enum OSKey
{
    OS_KEY_NULL,
    
    OS_KEY_0,
    OS_KEY_1,
    OS_KEY_2,
    OS_KEY_3,
    OS_KEY_4,
    OS_KEY_5,
    OS_KEY_6,
    OS_KEY_7,
    OS_KEY_8,
    OS_KEY_9,

    OS_KEY_A,
    OS_KEY_B,
    OS_KEY_C,
    OS_KEY_D,
    OS_KEY_E,
    OS_KEY_F,
    OS_KEY_G,
    OS_KEY_H,
    OS_KEY_I,
    OS_KEY_J,
    OS_KEY_K,
    OS_KEY_L,
    OS_KEY_M,
    OS_KEY_N,
    OS_KEY_O,
    OS_KEY_P,
    OS_KEY_Q,
    OS_KEY_R,
    OS_KEY_S,
    OS_KEY_T,
    OS_KEY_U,
    OS_KEY_V,
    OS_KEY_W,
    OS_KEY_X,
    OS_KEY_Y,
    OS_KEY_Z,
    OS_KEY_COUNT,
}OSKey;

typedef struct OSKeyState
{
    bool pressed;
}OSKeyState;

typedef struct OSFileFindOptionalParams
{
    OSFileFindType type;
}OSFileFindOptionalParams;

typedef struct OSFileFindIter
{
    u8 _opaque;
}OSFileFindIter;

typedef struct OSFileInfo
{
    str8 name;
    OSFileAttributeFlags attrs;
}OSFileInfo;

typedef struct OSExceptionInfo
{
    //todo put meaningfull platform independent info heres
    u32 _placeholder;
}OSExceptionInfo;

typedef struct OSEnvironVar
{
    str8 key;
    str8 value;
}OSEnvironVar;

BASE_CREATE_ARRAY_VIEW_DECLS_DEFS(OSEnvironVarArray, OSEnvironVar)

typedef enum OSStdioKind
{
    OS_STDIO_INHERIT,
    OS_STDIO_PIPE,
    OS_STDIO_FILE,
    OS_STDIO_MERGE,
}OSStdioKind;

typedef struct OSStdio
{
    OSStdioKind kind;
    OSHandle handle;
}OSStdio;

typedef struct OSProcessOpenInfo
{
    str8 app;
    Str8Array args;
    OSEnvironVarArray *env;

    OSStdio out;
    OSStdio err;
}OSProcessOpenInfo;

#if OS_WIN32 == 1
#include "win32/osCoreWin32.h"
#elif OS_LINUX == 1
#include "linux/osCoreLinux.h"
#else
#error Platform not defined
#endif

OSState *OSInit(Arena *arena, str8 progName);
OSState *OSGetState(void);

bool OSHandleEquals(OSHandle a, OSHandle b);
bool OSIsHandleValid(OSHandle handle);
void* OSReserveMemory(u64 size);
void OSCommitMemory(void *ptr, u64 size);
void OSDecommitMemory(void *ptr, u64 size);
void OSFreeMemory(void *ptr, u64 size);
void OSSetAccessMemory(void *ptr, u64 size, OSMemoryAccessKind flags);

void OSEnableVirtualTerminalSequenceProcessing(void);
bool OSStdoutIsRedirected(void);

// files
OSHandle OSFileOpen(str8 path, bool createLeadingDir, OSFileAccessFlags accessFlags, OSFileCreationKind creationKind);
void OSFileWrite(OSHandle fileHandle, u8 *bytes, u64 numBytes);
void OSFileWriteStr8(OSHandle fileHandle, str8 str);
void OSFileWriteU32(OSHandle fileHandle, u32 n);
void OSFileWriteU64(OSHandle fileHandle, u64 n);
void OSFileWritePrintf( OSHandle fileHandle, char *fmt, ...);
OSFileAttributeFlags OSFileGetAttributesFromPath(str8 path);
void OSFileSetAttributesFromPath(str8 path, OSFileAttributeFlags flags);

u64 OSFileRead(OSHandle handle, U8Array buffer);
U8Array OSFileReadAll(struct Arena *arena, OSHandle handle);
U8Array OSFileReadAllPath(struct Arena *arena, str8 path);
bool OSFileWriteAll(str8 path, U8Array bytes, bool createLeadingDir, bool overwrite);
bool OSFileWriteAllStr8(str8 path, str8 str, bool createLeadingDir, bool overwrite);
bool OSFileCopy(str8 path, str8 dest, bool overwrite);

void OSFileClose(OSHandle handle);

bool OSPathExists(str8 path);
bool OSPathIsDirectory(str8 path);
u64 OSGetFileSize(str8 path);
u64 OSGetFileSizeFromHandle(OSHandle handle);
str8 OSGetFull9Path(struct Arena *arena, str8 path);
bool OSPathCopy(str8 path, str8 dest, bool overwrite, bool recursive);
bool OSPathMatch(str8 path, str8 pattern);

bool OSFileDelete(str8 path);
bool OSDirectoryDelete(str8 path, bool recursive);
bool OSDirectoryCopy(str8 path, str8 dest, bool overwrite, bool recursive);

bool OSPathDelete(str8 path, bool recursive);
void OSPathSetAttribute(str8 path, OSFileAttributeFlags flags, bool recursive);
bool OSCreateDirectory(str8 path, bool createIntermediateDirs);

OSFileFindIter *OSFindFileBegin(struct Arena *arena, str8 path, OSFileFindOptionalParams *opt);
bool OSFindFileNext(struct Arena *arena, OSFileFindIter *iter, OSFileInfo *out);
void OSFindFileEnd(OSFileFindIter *iter);

Str8List OSGetFilePaths(Arena *arena, str8 dir, str8 pattern, bool recursive);

// process
str8 OSGetProgramPath(Arena *arena);
str8 OSGetProgramName(void);
str8 OSGetProgramDirectory(Arena *arena);
str8 OSGetProgramLogsDirectory(Arena *arena);

void OSProcessClose(OSHandle procHandle);
void OSProcessWait(OSHandle procHandle); //wait on it to finish
bool OSProcessReadStdoutStderr(struct Arena *arena, OSHandle procHandle, str8 *stdoutStr, str8 *stderrStr);

OSHandle OSProcessOpen(struct Arena *arena, OSProcessOpenInfo info);
OSHandle OSProcessOpenShell(struct Arena *arena, OSProcessOpenInfo info);

OSPipe OSPipeOpen();
void OSPipeClose(OSPipe pipe);
void OSPipeCloseRead(OSPipe pipe);
void OSPipeCloseWrite(OSPipe pipe);

OSHandle OSDynamicLibraryOpen(str8 name);
void *OSDynamicLibraryGetExportAddress(OSHandle dynLib, str8 name);
void OSDynamicLibraryClose(OSHandle);

// Date and time
DateTime OSGetSytemTime(void);
DateTime OSGetLocalTime(void);

u64 OSGetPerformanceCounter(void);
u64 OSGetPerformanceFrequency(void);

f64 OSConvertPerformanceCounterToMillisecondsF64(u64 counter);

//env
OSEnvironVarArray OSGetEnvironment(Arena *arena);
str8 OSGetEnvironmentVar(Arena *arena, str8 var);

// other
vec2i OSScreenCoordToClientCoord(OSHandle wndHandle, vec2i screen);
range2i OSClientRectFromWindow(OSHandle handle);
vec2i OSGetCursorScreenCoordPos(void);
vec2i OSGetCursorClientCoordPos(OSHandle wndHandle);

//threading
OSHandle OSGetCurrentThread(void);
void OSSetThreadDebuggerName(OSHandle thread, str8 name);
str8 OSGetThreadDebuggerName(OSHandle thread);

BASE_CREATE_EFFICIENT_LL_DECLS(OSHandleList, OSHandle)

global u64 gOSPerformanceFreq;
global OSState *gOSState;

#endif