#include "pogopdb.h"

// @ 0x10216f40 exact
int __fastcall PogoLocateDataSet(unsigned long id)
{
    void *ds = 0;
    while ((ds = PogoDbReadDataSetEx(ds, (void *)tls_10814)) != 0) {
        if ((*(unsigned int *)ds & 0x3fffffff) == id)
            break;
    }
    tls_1081c = (InlineData *)ds;
    return ds != 0;
}
