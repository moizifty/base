#ifndef OS_CORE_LINUX_H
#define OS_CORE_LINUX_H

#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/sendfile.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <spawn.h>
#include <fnmatch.h>
#include <dirent.h>
#include <errno.h>

#include "base/baseCoreTypes.h"

typedef struct OSFindFileIterLinux
{
    DIR *dir;
    struct dirent *findData;
    bool firstWasReturned;
}OSFindFileIterLinux;

typedef struct OSProcessLinux
{
    pid_t pid;
    
    bool running;
    bool closed;
}OSProcessLinux;

#endif