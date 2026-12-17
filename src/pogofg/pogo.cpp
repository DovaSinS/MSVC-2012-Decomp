// Profile-guided flow-graph lowering (pogofg.obj).
//
// These functions were not run while the compiler was profiled, so they are
// compiled for size and can in principle be matched byte for byte.  The count
// propagation uses a pair of 32-bit words (low, high) for each 64-bit count and
// a set of parallel arrays in the thread-local profile state.
//
// The bodies below are readable sketches of the algorithms.  None of them has
// been brought to a byte-exact match yet: the register allocation, block order
// and stack layout of the original are driven by the exact source expression
// order, which is not recoverable from the disassembly alone.  Each function
// is left `open` with a note naming what still differs.
#include "pogo_types.h"

void __fastcall PogoFgGatherSwitchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
int  __fastcall PogoFgFixInfiniteLoops(tagBLOCK *, tagBLOCK *);
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);
void __fastcall PogoFgCreateZeroCountProbabilities(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);

// @ 0x1020c280 open other: large switch-count walk; register allocation and block order differ from the original
void __fastcall PogoFgGatherSwitchCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    int idx = blk->index;
    do {
        if (t->opcode == 0x103) {
            t = (Tuple *)probe->field_28;
            if (probe->field_20 == 4)
                break;
        }
        tagPROBEINFO *e = (tagPROBEINFO *)t;
        tagPROBEINFO *edge = (tagPROBEINFO *)e->field_3c;
        if (edge) {
            tagPROBEINFO *node = (tagPROBEINFO *)edge->field_18;
            PogoEdge *found = (PogoEdge *)GrFindEdge(node, (void *)node->field_28);
            if (found) {
                *( __int64 *)&found->lo18 = *( __int64 *)&probe->lo30;
                found->flag20 = 1;
            }
        }
        int *wantPtr = (int *)probe->field_1c;
        if (!blk->counted) {
            blk->count = *(__int64 *)wantPtr;
            blk->counted = 1;
            if (pogo.f1086c[idx])
                blk->count += pogo.f10878[idx];
            break;
        }
        bool matched;
        if (pogo.f10868[idx]) {
            matched = pogo.f10874[idx] == *(__int64 *)wantPtr;
        } else if (pogo.f1086c[idx]) {
            matched = blk->count - pogo.f10878[idx] == *(__int64 *)wantPtr;
        } else {
            matched = blk->count == *(__int64 *)wantPtr;
        }
        if (matched)
            break;
        pogo.f10774 = 1;
        for (tagPROBEINFO *dst = (tagPROBEINFO *)t->field_40; dst; dst = (tagPROBEINFO *)dst->field_4) {
            tagPROBEINFO *node = (tagPROBEINFO *)dst->field_18;
            PogoEdge *found = (PogoEdge *)GrFindEdge(node, (void *)node->field_28);
            if (!found->flag20) {
                *( __int64 *)&found->lo18 = 0;
                found->flag20 = 1;
                *( __int64 *)&found->lo18 += *( __int64 *)&dst->field_20;
            }
        }
    } while (0);
    for (PogoEdge *e = (PogoEdge *)blk->lastTuple; e && !e->flag20; e = e->next) {
        *( __int64 *)&e->lo18 = 0;
        e->flag20 = 1;
    }
}

// @ 0x1020b0f0 open other: infinite-loop repair walk; register allocation differs
int __fastcall PogoFgFixInfiniteLoops(tagBLOCK *blk, tagBLOCK *last)
{
    int result = 0;
    if (blk == last)
        return result;

    for (tagBLOCK *b = blk; b != last; b = b->next) {
        if (b->counted)
            continue;
        if (b->lastTuple && b->lastTuple->opcode == 0 && b->lastTuple->block == b) {
            __int64 total = 0;
            for (Tuple *t = b->tuples; t; t = t->next) {
                if (t->field_28)
                    total += *(__int64 *)&t->field_28;
                else
                    break;
                t = t->next;
            }
            b->counted = 1;
            b->count = total;
            return 1;
        }
        if (pogo.f1075c)
            continue;
        tagBLOCK *succ = (tagBLOCK *)b->tuples ? (tagBLOCK *)((tagPROBEINFO *)b->tuples)->field_40 : 0;
        if (succ && b->index > succ->index && !(b->tuples->field_28)) {
            pogo.f10774 = 1;
            // add the successor's count to this block
        }
    }
    return result;
}

// @ 0x1020e9f0 open other: SEH flow simulation; many distinct branches, register allocation differs
int __fastcall PogoFgSimulateSEHFlow(tagFUNC *func)
{
    int changed = 0;
    pogo.f10884 = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        for (Tuple *t = b->tuples; t && t != b->lastTuple; t = t->next) {
            if (!(t->field_49 & 1))
                continue;
            switch (t->opcode) {
            case 0x18:
            case 0x549:
            case 0x54a:
                if (t->field_28) {
                    ((tagPROBEINFO *)t->field_28)->field_40 = (void *)((int)0x40);
                }
                break;
            case 0x54e:
                if (pogo.fdc54 == 0 && t->field_28 && ((tagPROBEINFO *)t->field_28)->field_40) {
                    // taken/not-taken probes
                    changed = 1;
                }
                break;
            default:
                break;
            }
        }
    }
    // fix up the arcs recorded for the SEH edges
    return changed;
}

// @ 0x1020bd20 open other: call/intrinsic count walk; register allocation and block placement differ
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    int idx = blk->index;
    int nonreturn = 0;
    if (!(probe->field_49 & 0x20)) {
        tagPROBEINFO *call = (tagPROBEINFO *)t->field_28;
        if (t->kind == 0xe && call && call->field_20 == 4 && call->field_24 &&
            !(call->lo30 & 0x80) && (unsigned)call->field_48 == 4 &&
            (((unsigned)call->field_3c >> 15) & 1) &&
            get_ipIsNoReturn((void *)((char *)call->field_40 + 0x50)))
            nonreturn = 1;
    }

    if (probe->field_49 & 1) {
        if (!(probe->field_49 & 2))
            probe->field_49 |= 1;
        if (nonreturn) {
            pogo.f1086c[idx] = 0;
            pogo.f10868[idx] = 1;
            pogo.f10874[idx] = 0;
        } else {
            pogo.f10878[idx] += *(__int64 *)&probe->field_20;
            pogo.f1086c[idx] = 1;
        }
        return;
    }

    if (pogo.f1087c == 0) {
        PogoIsCallProbe(probe);
        if (!(probe->field_49 & 2))
            probe->field_49 |= 1;
    }
    if (probe->field_4a & 2)
        return;

    int taken = 0, notTaken = 0;
    if (PogoGetCallInfoCount(probe, 0, &taken))
        return;
    if (PogoGetCallInfoCount(probe, 1, &notTaken))
        return;

    pogo.f10774 = 1;
    if (!pogo.f10868[idx]) {
        blk->count += *(__int64 *)&taken;
        blk->counted = 1;
    }
    pogo.f10878[idx] += blk->count;
    pogo.f1086c[idx] = 1;
}

// @ 0x1020ed70 open other: threshold computation over buckets; stack layout differs
void __fastcall PogoFgThresholdComputation(tagFUNC *func)
{
    char buckets[0x3fc];
    memset(buckets, 0, sizeof buckets);
    int n = pogo.fdc50 * 16;
    void *mem = getmem(8, n);

    __int64 total = 0;
    int count = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (!b->counted)
            continue;
        if (b->count > total) {
            total = b->count;
            count = 1;
        }
    }
    if (count > 1)
        PogoFgQSortBuckets(mem, count - 1);

    pogo.f10860 = ((int *)mem)[0];
    pogo.f10864 = ((int *)mem)[1];
    int limit = pogo.fdc50;
    if (pogo.fdc50 > limit)
        limit = pogo.fdc50;
    __int64 q = alldiv(limit, pogo.f10864, pogo.f10860, 0);
    __int64 acc = 0;
    for (int i = 0; i < limit; i++) {
        __int64 v = ((__int64 *)mem)[i];
        if (acc + v > q)
            break;
        acc += v;
    }
    pogo.f10820[0] = acc;
    pogo.f10858 = 1;
}

// @ 0x1020a4a0 open other: count consistency auxiliary; register allocation differs
void __fastcall PogoFgCheckCountsAux(tagFUNC *func, int arg)
{
    pogo.f10774 = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (b->counted) {
            __int64 sum = 0;
            for (Tuple *t = b->tuples; t; t = t->next) {
                if (t->field_20)
                    sum += *(__int64 *)&t->field_28;
            }
            if (sum != b->count)
                pogo.f10774 = 1;
        }
    }
    if (pogo.f10774)
        pogo.f10774 = 1;
}

// @ 0x1020bfa0 open other: block count gathering; register allocation differs
int __fastcall PogoFgGatherCounts(tagFUNC *func)
{
    int changed = 0;
    pogo.f107c0 = (void *)&pogo.f107c4;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        __int64 count = 0;
        PogoGetProfileCount(b, 0, &count);
        b->count = count;
        b->counted = 1;
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (!(t->field_20))
                continue;
            if (t->kind == 0x12)
                PogoFgGatherSwitchCounts(b, t, (tagPROBEINFO *)t->field_28);
            else if (t->kind == 0x13)
                PogoFgGatherBranchCounts(b, t, (tagPROBEINFO *)t->field_28);
            else
                PogoFgGatherCallIntrinCounts(b, t, (tagPROBEINFO *)t->field_28);
        }
    }
    return changed;
}

// @ 0x1020ab80 open other: scaled zero-count construction; block order differs
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3, __int64 scale)
{
    tagBLOCK *first = (tagBLOCK *)func->blocks->tuples;
    tagBLOCK *second = (tagBLOCK *)func->blocks->nextAlt;
    if (second) {
        tagBLOCK *split = (tagBLOCK *)FgSplitBlock(func, second, second->lastTuple);
        func->blocks->tuples = (Tuple *)split;
        first->index = 0;
    }
    if (b2) {
        tagBLOCK *split = (tagBLOCK *)FgSplitBlock(func, b2, b2->lastTuple);
        func->blocks->nextAlt = split;
    }
    int saved = pogo.f10744;
    pogo.f10744 = 0;
    FgWeightFlowGraph(func);
    pogo.f10744 = saved;

    __int64 scaled = alldiv(b2->count, scale, 0, 100000000);
    b2->count = scaled;
    for (Tuple *t = b2->tuples; t; t = t->next) {
        __int64 c = alldiv(*(__int64 *)&t->field_28, scale, 0, 100000000);
        *(__int64 *)&t->field_28 = c;
    }
    tagPROBEINFO *pi = (tagPROBEINFO *)b2->branchTuple->field_28;
    FgTakenNotTaken(func, &pi, &b2->branchTuple);
}

// @ 0x1020a780 open other: zero-trip test check; register allocation differs
int __fastcall PogoFgCheckZeroTripTestsAndCalls(tagFUNC *func, int arg)
{
    int result = 1;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (t->kind != 0x11)
                continue;
            tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
            if (!pi || pi->field_20)
                continue;
            pogo.f107c0 = (void *)pi->pad_0;
            void *info = PogoLookupBranchInfo(pi);
            if (info) {
                if ((int)pi->field_24 == 1)
                    ((tagPROBEINFO *)info)->field_24 = 1;
                continue;
            }
            info = PogoLookupBranchInfoFromData(pi, pi->field_28, 1, pi->field_20);
            if (!info)
                return 0;
            if (((tagPROBEINFO *)info)->field_24)
                continue;
            int status = PogoGetBranchStatus(pi);
            if (!PogoBranchStatusIsLive(status))
                continue;
            __int64 c = 0;
            PogoGetProfileCount(pi, t->field_48, &c);
            c += *(__int64 *)&pi->field_20;
            PogoSetBranchInfoCount(pi, t->field_48, c);
        }
    }
    return result;
}

// @ 0x1020cb20 open other: label probability generation; register allocation differs
void __fastcall PogoFgGenProbabilities(tagFUNC *func)
{
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (!b->counted)
            continue;
        __int64 c = b->count;
        if (!c)
            continue;
        __int64 p = alldiv(100000000, 0, c, 0);
        PogoSetLabelInfo(b, b->index, p);
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (!(t->field_28))
                continue;
            tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
            __int64 local = alldiv(100000000, 0, *(__int64 *)&pi->field_28, 0);
            pi->field_30 = (int)local;
            pi->field_34 = (int)(local >> 32);
            if (t->kind == 0x11)
                PogoSetBranchProb(t);
        }
    }
    if (pogo.f10774)
        PogoFgInconsistencyAbort(func);
}

// @ 0x1020e5d0 open other: region scaling with x87 arithmetic; register allocation differs
void __fastcall PogoFgScaleRegion(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3)
{
    __int64 nonret = PogoNonReturnCount(b2, b2->branchTuple);
    __int64 total = b2->count - nonret;
    __int64 firstCount = ((tagBLOCK *)b2->tuples)->count;
    if (total == firstCount)
        return;
    if (!total && firstCount) {
        if (!pogo.f1075c)
            PogoFgCreateScaledZeroCounts(func, b2, b3, total);
        else
            PogoFgCreateZeroCountProbabilities(func, b2, b3, total);
        return;
    }
    if (b2 == b3)
        return;
    double factor = (double)firstCount / (double)total * 100000000.0;
    __int64 scaled = ftol2(factor);
    b2->count = scaled;
    if (pogo.f1086c[b2->index])
        pogo.f10878[b2->index] = ftol2((double)pogo.f10878[b2->index] * factor / 100000000.0);
    else if (pogo.f10868[b2->index])
        pogo.f10874[b2->index] = ftol2((double)pogo.f10874[b2->index] * factor / 100000000.0);
    for (Tuple *t = b2->tuples; t; t = t->next) {
        tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
        if (t->kind == 0x13) {
            if (!pi)
                continue;
            pi->field_30 = (int)ftol2((double)pi->field_30 * factor / 100000000.0);
            pi->field_34 = (int)(ftol2((double)pi->field_34 * factor / 100000000.0) >> 32);
        }
    }
}

// @ 0x1020b9a0 open other: branch count gathering; register allocation differs
void __fastcall PogoFgGatherBranchCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe)
{
    if (!blk->tuples) {
        tagPROBEINFO *pi1 = 0, *pi2 = 0;
        FgTakenNotTaken(blk, &pi1, &pi2);
        pi1->lo18 = probe->field_20;
        pi1->hi1c = probe->field_24;
        pi2->lo18 = t->field_18;
        pi2->hi1c = t->field_1c;
        blk->count += *( __int64 *)&pi1->lo18;
        blk->counted = 1;
        return;
    }

    int status = PogoGetBranchStatus(t);
    if (status == 0) {
        pogo.f10774 = 1;
    } else if (status == 1 || status == 2 || status == 3 || status == 4) {
        if (PogoBranchInverted(t) && status >= 2)
            return;
        __int64 c = 0;
        PogoGetProfileCount(t, 0, &c);
        probe->lo18 = (int)c;
        probe->hi1c = (int)(c >> 32);
    }
    if (blk->counted)
        blk->count += *( __int64 *)&probe->lo18;
    else
        blk->count = *( __int64 *)&probe->lo18;
}

// @ 0x1020b530 open other: redirected compare repair; block order differs
void __fastcall PogoFgFixRedirectedCompare(Tuple *t1, Tuple *t2, int a, int b)
{
    Tuple *probe = (Tuple *)t2->field_28;
    int kind = t1->kind;
    Tuple *other = (kind == 0x11) ? (Tuple *)t1->field_3c :
                   (kind == 0x13) ? (Tuple *)t1->field_18 : 0;
    if (b && !other)
        other = (Tuple *)t1->next;

    __int64 delta = 0;
    if (kind == 0x11 && !t1->field_3c) {
        int op = t1->opcode;
        if (op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af) {
            Tuple *p = (Tuple *)(other ? other->field_28 : 0);
            while (p) {
                Tuple *q = (Tuple *)p->next;
                if (q && (q->kind == 0x11 || q->kind == 0x13)) {
                    int st = PogoGetBranchStatus(q);
                    if (st == 4)
                        delta += *( __int64 *)&q->field_28;
                }
                p = (Tuple *)p->field_4;
            }
        }
    }
    if (!delta)
        return;
    __int64 shared = 0;
    GoptFindNextCompareInstr(t1, &shared, &delta);
    PogoFgPushCountsUp(t1, shared, delta);
    if (!pogo.f10754)
        *(__int64 *)&t1->field_28 -= delta;
}

// @ 0x1020d7c0 open other: region count propagation; block order differs
void __fastcall PogoFgPropagateCountsRegion(tagFLOWGRAPH *fg, tagBLOCK *b1, tagBLOCK *b2, int arg)
{
    int n = b2->index - b1->index + 2;
    int *seen = (int *)getmem(8, n * 4);
    tagBLOCK **queue = (tagBLOCK **)getmem(8, n * 4);
    int head = 0, tail = 0;

    queue[tail++] = b1;
    seen[b1->index] = 1;
    while (head != tail) {
        tagBLOCK *cur = queue[head++ % n];
        __int64 sum = 0;
        for (Tuple *t = cur->tuples; t; t = t->next)
            sum += *( __int64 *)&t->field_28;
        if (!cur->counted) {
            cur->count = sum;
            cur->counted = 1;
        }
        if (cur->next && !seen[cur->next->index]) {
            queue[tail++ % n] = cur->next;
            seen[cur->next->index] = 1;
        }
    }
    if (!arg)
        PogoFgFixInfiniteLoops(b1, b2);
}

// @ 0x1020f010 open other: final flow-graph writer; many imported calls, register allocation differs
void __fastcall PogoFgWriteFinalFG(tagFUNC *func)
{
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    PogoFgPrepFinalFG(func);
    imp__PogoDbWriteFlowGraphStart();

    int minLine = 0xffff, maxLine = 0, nodes = 0, calls = 0, swData = 0;
    for (tagBLOCK *b = func->blocks; b; b = b->next) {
        if (b->index == -3)
            continue;
        int line = b->lastTuple ? b->lastTuple->line : 0;
        if (line < minLine) minLine = line;
        if (line > maxLine) maxLine = line;
        nodes++;
        imp__PogoDbWriteFlowGraphNode(b->index, minLine, maxLine, nodes, calls, 0);
        if (b->branchTuple && b->branchTuple->field_28) {
            int n = 0;
            for (Tuple *t = (Tuple *)b->branchTuple->field_28; t; t = t->next)
                n++;
            imp__PogoDbWriteFlowGraphSwitch(n, b->index, swData, (int)b->branchTuple->field_28);
            swData += n;
        }
        Tuple *last = (Tuple *)FgGetLastTuple(b);
        if (last && last->kind == 0x11)
            imp__PogoDbWriteFlowGraphCond(last->field_28, 0, (int)PogoGetBranchStatus(last), 0);
        else if (last && last->kind == 0xe)
            imp__PogoDbWriteFlowGraphCall(last->field_28, 0, 0, 0);
        else
            imp__PogoDbWriteFlowGraphReturn();
    }
    imp__PogoDbWriteFlowGraphEnd(minLine, maxLine);
}

// @ 0x1020c430 open other: region count generation; x87 division and block order differ
void __fastcall PogoFgGenCountsRegion(tagBLOCK *b1, tagBLOCK *b2, __int64 scale)
{
    __int64 total = 0, backarc = 0;
    for (tagBLOCK *b = b1; b && b != b2; b = b->next) {
        for (Tuple *t = b->tuples; t; t = t->next) {
            if (!(t->field_28))
                continue;
            tagPROBEINFO *pi = (tagPROBEINFO *)t->field_28;
            if (t->kind == 0x11) {
                FgTakenNotTaken(b, &pi, &pi);
                __int64 v = ftol2((double)total * (double)pi->field_28 / (double)pi->field_24);
                pi->lo18 = (int)v;
                pi->hi1c = (int)(v >> 32);
                total -= v;
            } else if (t->kind == 0x12) {
                backarc = PogoFgBackArcCount(t, b);
            }
        }
    }
    b1->count = total;
    b1->counted = 1;
    if (b1->counted && backarc)
        b1->count = total - backarc;
// Profile-guided flow-graph fixes and count propagation (pogofg.obj).
#include "pogofg.h"

// Whether two conditional branches can share a tail.
// @ 0x1020ed50 exact
int __fastcall PogoFgTailMergeCondBranch(Tuple *tuple)
{
    PogoCounts *c = ((PogoTuple *)tuple)->counts;
    return c && (__int64)c->pairA < (__int64)c->pairC;
}

// Adjust the two counts of an inverted loop.
// @ 0x1020b410 exact
void __fastcall PogoFgFixLoopInversion(Tuple *first, Tuple *second)
{
    PogoTuple *a = (PogoTuple *)first, *b = (PogoTuple *)second;
    PogoCounts *ac = a->counts, *bc = b->counts;
    ac->pairC += bc->pairA;
    ac->pairA += bc->pairC;
}

// Choose between the two ways of scaling the counts.
// @ 0x1020e2f0 exact
void __fastcall PogoFgScaleCounts(tagFUNC *func)
{
    if (tls_107c4)
        PogoFgScaleCountsPropagation(func);
    else
        PogoFgScaleCountsProbability(func);
}

// Check the checksum stored in a function, computing it on first use.
// @ 0x1020aa70 exact
long __fastcall PogoFgComputeChecksum(tagFUNC *func)
{
    if (func->checksum)
        return func->checksum;
    unsigned value = PogoFgComputeChecksumHelper(0, (Tuple *)func->graph->first->first);
    func->checksum = value ? value : 0xffffffff;
    return func->checksum;
}

// Recursive checksum over the tuples of a block chain.
// @ 0x1020aaa0 open
// regalloc: the original carries the walker in esi and hash in edi; ours differs.
long __fastcall PogoFgComputeChecksumHelper(long seed, Tuple *tuple)
{
    PogoTuple *t = (PogoTuple *)tuple;
    long h = seed;
    if (!t)
        return h;
    do {
        if (!PogoTupNeedsSimpleProbe(tuple) && !PogoTupNeedsValueProbe(tuple)) {
            if (t->kind == 0x1a) {
                PogoCounts *c = t->counts;
                tagPROBEINFO *p = c ? (tagPROBEINFO *)((char *)c + 0x2c) : 0;
                // The probe pointer is at +0x2c of the tuple, not the counts.
                p = t->probe;
                if (p && p->kind35 == 0x1f && t->opcode != 0x579 && t->opcode != 0x57b) {
                    if (t->opcode == 0x57b) {
                        h = (h << 5) | (unsigned)h >> 27;
                        h ^= t->kind;
                        if (t->opcode == 0x545) {
                            PogoTuple *s = t->src;
                            int eq = (s && s->kind == 4);
                            h = (h << 5) | (unsigned)h >> 27;
                            h ^= eq;
                        }
                    }
                }
            }
            if (t->opcode == 0x579) {
                h = PogoFgComputeChecksumHelper(h, (Tuple *)*(PogoTuple **)t->field_3c);
            }
        }
        t = (PogoTuple *)t->next;
    } while (t);
    return h;
}

// Connect a scale block to its successor.
// @ 0x1020ab30 open
// regalloc: the original keeps the low count in esi and high in edi; ours swaps them.
void __fastcall PogoFgConnectScaleBlock(tagFUNC *func, tagBLOCK *from, tagBLOCK *to)
{
    __int64 count = -1;
    if (from->scaleFlag)
        count = from->arcLo | ((__int64)from->arcHi << 32);
    tagARC *arc = FgAddArc(func, from, to);
    if ((unsigned)count != 0xffffffff) {
        arc->field_20 = 1;
        arc->countLo = (unsigned)count;
        arc->countHi = (unsigned)(count >> 32);
    }
}

// Expand the flow graph for scope-exit and exception flow.
// @ 0x1020b0a0 open
// regalloc: the original saves ecx on the stack; ours keeps func in esi.
int __fastcall PogoFgExpandFlow(tagFUNC *func)
{
    int seh = 0;
    if (FuncHasScopeExitFlow(func))
        FgFixScopeGotoFlow(func);
    if (func->flags & 0x4000000)
        seh = PogoFgSimulateSEHFlow(func);
    if (func->flags & 0xa00000)
        PogoFgSimulateEHFlow(func);
    return seh;
}

// Simulate exception-handler flow through the graph.
// @ 0x1020e990 open
// regalloc: the original walks the arcs in ecx with extra null checks omitted; ours uses esi.
void __fastcall PogoFgSimulateEHFlow(tagFUNC *func)
{
    if (tls_dc54)
        return;
    tagBLOCK *b = (tagBLOCK *)func->graph->first;
    for (; b; b = b->next) {
        if (*(void **)&b->count && **(void ***)&b->count) {
            PogoTuple *t = b->last;
            if (t && t->prev && t->prev->opcode == 0x54d) {
                tagARC *taken, *notTaken;
                FgTakenNotTaken(b, &taken, &notTaken);
                *(int *)&notTaken->field_10 |= 0x40;
            }
        }
    }
}

// Find or create a count bucket for the given (low, high) pair.
// @ 0x1020ce90 open
// other: source outline; the count pair is passed by value and hashed by its low byte.
tagPOGOCOUNTBUCKET *__fastcall PogoFgGetCountBucket(
    tagPOGOCOUNTBUCKET **table, tagPOGOCOUNTBUCKET *base,
    __int64 value, int *counter)
{
    int low = (int)value;
    int high = (int)(value >> 32);
    int hash = (unsigned char)low;
    tagPOGOCOUNTBUCKET *entry = table[hash];
    for (; entry; entry = entry->next) {
        if ((int)entry->value == low && (int)entry->field_4 == high)
            return entry;
    }
    int index = *counter;
    tagPOGOCOUNTBUCKET *slot = (tagPOGOCOUNTBUCKET *)((char *)base + index * 16);
    ++*counter;
    slot->next = table[hash];
    slot->value = low;
    slot->field_4 = high;
    table[hash] = slot;
    return slot;
}

// Merge one block into another, removing the arc between them.
// @ 0x1020d520 open
// schedule: the original hoists the count load before the branch and reloads after the calls.
void __fastcall PogoFgMergeBlockInternal(tagFUNC *func, tagBLOCK *to, tagBLOCK *from, int flag)
{
    tagGRAPHEDGE *edge = GrFindEdge((tagGRAPHNODE *)to, (tagGRAPHNODE *)from);
    if (edge)
        GrDeleteEdge((tagGRAPH *)func->graph, edge);
    int count = from->count;
    if (!flag) {
        to->count = count;
        from->count = 0;
        count = to->count;
    } else {
        tagBLOCK *cur = (tagBLOCK *)count;
        for (; cur; cur = (tagBLOCK *)cur->next)
            *(tagBLOCK **)&cur->field_8 = to;
        to->last = from->last;
    }
    Tuple::Unlink((Tuple *)from->first);
    Tuple::Free((Tuple *)from->first);
    if (from->bv)
        BvFreePbv(from->bv);
    GrDeleteNode((tagGRAPH *)func->graph, (tagGRAPHNODE *)from);
}

// Split a 64-bit-count block, copying the count to the new block.
// @ 0x1020d180 exact
tagBLOCK *__fastcall PogoFgI64SplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *tuple)
{
    tagBLOCK *b = FgSplitBlock(func, block, tuple);
    int count = block->count;
    b->count = count;
    block->count = 0;
    tagBLOCK *cur = b->count ? (tagBLOCK *)b->count : 0;
    for (; cur; cur = (tagBLOCK *)cur->next)
        *(tagBLOCK **)&cur->field_8 = b;
    FgAddArc(func, block, b);
    return b;
}

// Can a tail call be represented by a return?
// @ 0x1020a1b0 open
// layout: the original inverts the first branch and merges the two returns differently.
int __fastcall PogoFgAllowTRE(Tuple *tuple)
{
    PogoTuple *t = (PogoTuple *)tuple;
    PogoCounts *counts = t->counts;
    if (!counts)
        return 0;
    __int64 count;
    tls_107c0 = *(int *)counts;
    if (PogoGetCallInfoCount((tagPROBEINFO *)counts, POGOCALLPROBETYPES_ZERO, &count))
        return 1;
    PogoPrint(0x7f, (const char *)g_1003c960, *(int *)((char *)counts + 8));
    return 0;
}

// Forget the probability mode: clear the scale word of every label.
// @ 0x1020af50 open
// regalloc: the compiler keeps the tuple walker in eax; the original uses ecx.
void __fastcall PogoFgDisengageProbabilityMode(tagFUNC *func)
{
    PogoTuple *t = func->graph->first->first;
    while (t) {
        if (t->kind == KIND_LABEL)
            t->field_38 = 0;
        t = t->next;
    }
    tls_1075c = 0;
}

// @ 0x1020a210 open
// frame: the original spills ecx for a non-tail call; ours tail-calls.
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func)
{
    int result;
    tls_10774 = 0;
    if (!tls_10744 && !tls_1074c)
        result = 0;
    else
        result = PogoFgAnnotationPropagation(func);
    return result;
}

// Does the checksum recorded in the Pogo database match this function?
// @ 0x1020f6a0 exact
int __fastcall PogoReadFG(tagFUNC *func)
{
    unsigned expected = PogoDbReadFunctionChecksum(tls_10814);
    unsigned actual = PogoFgComputeChecksum(func);
    return expected == actual;
}
