#include "fleet/p2dpc_s016.h"

extern void *d3dCompilerHandle;
extern void *dpcmiHandle;
extern void *global_symtab_lock;
extern void *create_new_value();

struct AutoWriteLock {
    AutoWriteLock(void *lock, char *file, int line);
    ~AutoWriteLock();
    void *field_0;
    unsigned char field_4;
};

// @ 0x1022a890 open inline: the original's SingletonPtr casts use a lock and a global; the build inlines the constructor differently
void *__cdecl sub_1022a890()
{
    if (d3dCompilerHandle) return d3dCompilerHandle;
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    if (!d3dCompilerHandle)
        d3dCompilerHandle = create_new_value();
    return d3dCompilerHandle;
}

// @ 0x1022a8e0 open inline: the original's SingletonPtr casts use a lock and a global; the build inlines the constructor differently
void *__cdecl sub_1022a8e0()
{
    if (dpcmiHandle) return dpcmiHandle;
    AutoWriteLock lock(global_symtab_lock, 0, 0);
    if (!dpcmiHandle)
        dpcmiHandle = create_new_value();
    return dpcmiHandle;
}
