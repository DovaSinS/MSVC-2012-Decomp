// build: ltcg
#include "zero_trip.h"

void __fastcall PogoSetBranchInfoCount(tagPROBEINFO *, POGOARCTYPES, __int64);

// Its body is in pogo.cpp; here it lets the compiler see, as the whole-program build did, which arguments nobody reads.
__declspec(noinline) void __fastcall PogoSetBranchCount(Tuple *t, POGOARCTYPES, __int64)
{
    tagPROBEINFO *probe = t->probe;
    tls_107c0 = probe->site;
    PogoSetBranchInfoCount(probe, ARC_0, 0);
}

// A loop branch gets its zero-trip counter (copy is null), or the test `branch` has just been copied to `copy`.
// @ 0x10206aa0 open 94% regalloc: the whole body. The original keeps branch in edi and its probe in ebx, ours the other way
// round; it enters both loops at the top, ours jumps to the call at the bottom; and it counts up tls_10800 before
// reading counter->probe.
void __fastcall PogoProbeZeroTripTest(tagFUNC *func, Tuple *branch, Tuple *copy)
{
    tagPROBEINFO *probe = branch->probe;
    if (!copy) {
        if (tls_1073c == 1) {
            Tuple *start = Tuple::FindPrevBB(branch, 0x1a);
            tls_dcbc = branch->line;
            // volatile: the original reads the line a second time
            unsigned short line = *(volatile unsigned short *)&branch->line;
            if (line)
                tls_dcb0 = line + func->firstLine;
            Tuple *counter = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PPT_LOOP, 0));
            counter->probe->counter = ++tls_10800;
            Tuple::InsertBefore(start->prev, counter);
            PogoSetBranchStatusDammit(probe, PBS_0);
            probe->values[2] = counter;
            probe->values[0] = PogoMakeProbeTmpVar(g_103fa1f0);
            probe->values[1] = PogoMakeProbeTmpVar(g_103fa1f0);
            probe->flags_16 |= 0x80;
        } else {
            if (!PogoIsProbeableLoopBranch(branch))
                return;
            if (PogoZTripBranchIsDead(branch))
                probe->flags_16 |= 0x80;
        }
        Tuple *t = branch;
        for (;;) {
            t = Tuple::FindPrevInstrBB(t);
            if (!t)
                return;
            tagPROBEINFO *p = t->probe;
            if (!p)
                continue;
            if (p->type == PROBE_LOOP) {
                t->probe = 0;
                continue;
            }
            if (tls_1073c == 1) {
                if (p->type != PROBE_CALL || (p->flags_49 & 0x20) || !PogoAllowZeroTripTest(t))
                    continue;
                p->values[2] = PogoMakeProbeTmpVar(g_103fa1f0);
                p->values[3] = PogoMakeProbeTmpVar(g_103fa1f0);
            }
            p->values[0] = branch;
        }
    }
    probe->copied = 1;
    tagPROBEINFO *other = copy->probe;
    other->field_15 = probe->field_15;
    if (tls_1073c == 1 || !PogoLookupBranchInfoFromData(other->site, other->counter, 1, (POGOBRANCHTYPE)other->number))
        PogoSetBranchStatusDammit(probe, PogoGetBranchStatus(other));
    if (tls_1073c == 1) {
        other->flags_16 |= 0x200;
        probe->flags_16 |= 0x404;
        other->flags_16 |= 8;
    } else if (probe->flags_16 & 0x40) {
        PogoSetBranchCount(copy, ARC_0, 0);
    }
    for (;;) {
        branch = Tuple::FindPrevBB(branch, KIND_CALL);
        if (!branch)
            return;
        copy = Tuple::FindPrevBB(copy, KIND_CALL);
        tagPROBEINFO *p = branch->probe;
        if (!p || (p->flags_49 & 0x20))
            continue;
        tls_107c0 = p->site;
        if (tls_1073c == 2 && !PogoIsCallProbe(p->counter + 2 + p->copies * 2))
            copy->probe = 0;
        else
            p->copies = 1;
    }
}
