#include "seh.h"
#include "try_info.h"

struct tagFUNC;
extern __declspec(thread) int tls_dbe0, tls_dbe4, tls_dbe8, tls_dbec, tls_dbf0, tls_dd48;
extern __declspec(thread) tagSEHINFO *tls_dbf4;
void preprocess_SEH(tagFUNC *);
void process_SEH(tagFUNC *);
tagSEHINFO *current_try();
tagSEHINFO *find_ti(tagSEHINFO *, int);
tagSYM *SehSymLook(sehSymFilterDefTab *, unsigned long);

// @ 0x101a1340 open 52% schedule: the minus-one store and the copy of func into edi precede the four initial TLS clears
void canon_SEH(tagFUNC *func)
{
    tls_dbe0 = 0;
    tls_dbe4 = 0;
    tls_dbf4 = 0;
    tls_dbe8 = 0;
    tls_dd48 = -1;
    tls_dbf0 = 0;
    tls_dbec = 0;
    preprocess_SEH(func);
    tls_dbf0 = 0;
    tls_dbec = 0;
    process_SEH(func);
}

// @ 0x101a1840 forced 0,1,2,4,5,7,8/3,6
int SehSymIsFilterDef(tagSYM *sym)
{
    for (tagSEHINFO *info = current_try(); info; info = find_ti(tls_dbf4, info->field_14))
        if (info->filters && SehSymLook(info->filters, sym->field_20))
            return 1;
    return 0;
}
