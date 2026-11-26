#include "osCoreLinux.h"

void ProgramMain(Str8List *);

int main(int argc, char **argv)
{
    BaseMainThreadEntry(ProgramMain, (i64)argc, argv);
    return 0;
}