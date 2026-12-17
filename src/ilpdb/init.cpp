// Opening the IL PDB.
// build: ltcg /GS
#include "ilpdb.h"

extern const unsigned short g_1003a7c8[];

// @ 0x101eddf0 open schedule: the build duplicates the fatal call and its argument pushes where the original shares one path
tagILPDB *__fastcall InitializePDB(unsigned short *path, unsigned short *name)
{
    tagILPDB *pdb = (tagILPDB *)p2malloc(sizeof(tagILPDB));
    unsigned short buf[0x404];
    unsigned int code;
    pdb->name = path;
    if (PDBOpen2W(path, g_1003a7c8, &code, buf, 0x400, pdb) == 0) {
        if (code == 11)
            fatal(0x12d, path);
        fatal(0x12c, path);
    }
    return pdb;
}
