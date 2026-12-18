// Other bgi.obj helpers.
// @ 0x101c3ab0 exact
#include "fleet/bgi_s028.h"

class ValidateNoWorkerWrite;

template <class T, class V> class AccessControlledBase {
public:
    operator const T() const;
};

template <class T, class V>
AccessControlledBase<T, V>::operator const T() const
{
    return g_103e7954;
}

template class AccessControlledBase<_tag_NSYMLIST, ValidateNoWorkerWrite>;

// @ 0x101c5f40 open other: compiler caches g_103e7954 in EDI instead of reloading it
void CollectUnsafeGlobal(tagSYMBOL *sym)
{
    if (!GlobalIsUnsafeCandidate(sym))
        return;
    if (Contains(&g_103e7954, sym))
        return;
    InsertSymbol(&g_103e7954, sym);
    tagSYM *info = SSGetBESym(sym);
    if (!info || !info->sym)
        return;
    info->sym->field_3c = 1;
}
