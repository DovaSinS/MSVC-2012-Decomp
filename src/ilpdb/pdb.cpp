// Reading IL out of a PDB stream.
// build: ltcg
#include "ilpdb.h"

// @ 0x101edd70 open regalloc: the original keeps the PDB pointer in edi and the data in ebx; the build reuses esi and puts data in edi
char *__fastcall GetMoreIL(tagILPDB *pdb, char *buf, unsigned int *size)
{
    void *stream;
    if (!PDBOpenStream(pdb->handle, buf, &stream))
        fatal(0x12c, pdb->name);
    int cb = StreamQueryCb(stream);
    char *data;
    if (cb > 0)
        data = (char *)p2malloc(cb);
    else
        data = 0;
    int read = cb;
    if (StreamRead(stream, 0, data, (unsigned int *)&read) != 0)
        StreamRelease(stream);
    *size = cb;
    return data;
}
