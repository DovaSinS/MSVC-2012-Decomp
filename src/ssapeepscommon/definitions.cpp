#include "ssa.h"

void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
extern __declspec(thread) unsigned *tls_123ec; // parent set, zero at a root

// @ 0x1013f760 forced 0,2,3,1
unsigned CleanSsaBaseSet(unsigned set)
{
    while (tls_123ec[set])
        set = tls_123ec[set];
    return set;
}

// @ 0x100804f0 open type: the build masks cl rather than ecx before the byte comparison; casting the tag also narrows the load
Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->udLink;
    *definition = def;
    if (def && (def->field_14 & 3) == 2)
        return def->udLink;
    return 0;
}

// @ 0x1008d490 open frame: the original reserves a stack word and calls SsaAddAllUses; the build tail-jumps
void PpSsaTupAppendSrc(Tuple *instruction, Tuple *source)
{
    SsaRemoveAllUses(instruction);
    Tuple::AppendSrc(instruction, source);
    SsaAddAllUses(instruction);
}

// @ 0x1019e5b0 open frame: the original reserves a stack word and calls SsaAddAllUses; the build tail-jumps
void PpSsaTupRemoveSrc(Tuple *instruction, Tuple *source)
{
    SsaRemoveAllUses(instruction);
    Tuple::RemoveSrc(instruction, source);
    SsaAddAllUses(instruction);
}
