// SSA peepholes: the pass that rewrites the rvalue and lvalue SSA names of a function.
// These four entry points drive one rename walk; each is reconstructed as the state
// machine of its basic blocks until its instructions and block order can be matched.
#include "fleet/tuple_s011.h"

enum SSACLASS { SC_ONE = 1, SC_TWO = 2, SC_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1 };

struct tagBLOCK;
struct tagFUNC;
struct tagARC;
struct tagBV;
struct tagSBV;
struct tagSBVNEXTPOS { int field_0, field_4, field_8; };
struct tagOPTRENAME;
struct tagSYM;
struct tagMEMPOOL;
struct pool;
struct MEMALLO { static pool *__fastcall GetPool(); };

// The compiler's thread state.  Field names state the offset when the meaning is unknown.
struct TlsBlock {
    char pad0[0x1e8];
    int f1e8;
    int f1ec;
    int f1f0;
    int f1f4;
    int f1f8;
    char pad1fc[0x7fc - 0x1fc];
    int f7fc;
    char pad800[0xdc50 - 0x800];
    int fdc50;
    char paddc54[0x11460 - 0xdc54];
    int f11460;
    int f11464;
    int f11468;
    int f1146c;
    char pad11470[4];
    int f11478;
    int f1147c;
    char pad11480[4];
    int f11484;
    int f11488;
    char pad1148c[4];
    int f11490;
    char pad11494[0x114a0 - 0x11494];
    int f114a0;
    char pad114a4[4];
    int f114a8;
    char pad114ac[4];
    int f114b0;
    int f114b4;
    int f114b8;
    char pad114bc[0x114c8 - 0x114bc];
    int f114c8;
    char pad114cc[0x114dc - 0x114cc];
    int f114dc;
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) TlsBlock tls_block;
extern const unsigned int BIT_masks[];
extern const unsigned int g_100013b4[];

template<class T, class V> struct AccessControlled { T value; };
struct ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned char RegAttrib[];

extern "C" void *__fastcall getmem(int, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);

void __fastcall SsaGoptPageInPhis(tagBLOCK *, tagBLOCK *, SSACLASS);
void __fastcall SsaGoptRenameRvals(tagBLOCK *, Tuple *, SSACLASS);
void __fastcall SsaGoptRenameLvals(tagBLOCK *, Tuple *, SSACLASS);
void __fastcall SsaOptKillReaching(Tuple *, tagBLOCK *, SSACLASS);
void __fastcall SsaOptPop(tagBLOCK *, SSACLASS);
int  __fastcall SsaOptHshLeaf(Tuple *);
tagOPTRENAME *__fastcall SsaObtainStackAndBv(Tuple *, Tuple *, tagBV **);
tagSBV *__fastcall SbvAlloc(tagBV *);
void __fastcall SsaRealloc(int, int);
void __fastcall SsaGoptRenamePhis(tagARC *, SSACLASS);
void __fastcall SsaGoptRenameOperation(Tuple *, tagBLOCK *);
tagOPTRENAME *__fastcall SsaOptMaintainAssociateSet(Tuple *, Tuple *, int, tagOPTRENAME *, tagOPTRENAME *, tagBLOCK *);
void __fastcall SsaGoptPushPhiLval(Tuple *, tagBLOCK *);
void __fastcall SsaGoptRenameRval(tagBLOCK *, Tuple *, Tuple *, int);
int  __fastcall SsaOptIsAliasedRenameCandidate(Tuple *);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *, Tuple *, Tuple *, tagBLOCK *, int);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *, SSA_CONTEXT, Tuple *, int, tagBLOCK *);
int  __fastcall SsaIgnoreSrcMd(Tuple *, Tuple *);
void __fastcall SsaOptWireRvalUse(Tuple *, Tuple *, int, tagBLOCK *, tagOPTRENAME *);
void __fastcall set_ssa_DefNo(unsigned);
int  __fastcall GrgIsDummyGlobreg(tagSYM *);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned);
tagBV *__fastcall BvAllocPbv(int);
unsigned __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned);
void __fastcall SbvSetBit(tagBV *, unsigned);
extern const unsigned int g_100011b4[];
extern const unsigned int BIT_clear_masks[];
Tuple *__fastcall SsaOptMakeSimplePhiNode(Tuple *, tagBLOCK *);
void __fastcall SsaOptPutPhiInTupleStream(Tuple *, tagBLOCK *, SSACLASS);
void __fastcall SsaOptInstantiateHshNoPhi(tagBLOCK *, tagBLOCK *, tagOPTRENAME *, SSACLASS);
void __fastcall set_isGcPtrRef(unsigned char);
Tuple *__fastcall GetListTailBeforeVolatilePas(Tuple *);
Tuple *__fastcall GetListTail(Tuple *);
void __fastcall AppendSrcMemRefRegs(Tuple *, Tuple *);
Tuple *__fastcall Copy(Tuple *, unsigned);
Tuple *__fastcall UseLeaf(Tuple *);

struct FuncBody {
    char pad0[0xc];
    int field_c;
    char pad10[8];
    int field_18;
    int field_1c;
    int field_20;
};
struct FuncInner { FuncBody *body; };
struct tagFUNC { char pad0[8]; FuncInner *field_8; };

struct KeyValue {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
};

// 0x1005bf80: walk the statement stack of a function and rename every SSA name.
// @ 0x1005bf80 open layout: profiled and split; the state-machine body covers every block and call but its instructions, registers and cold block order are not the original's
void __fastcall SsaGoptOptimize(tagFUNC *func, int, SSACLASS cls)
{
    enum PC {
        P_ENTRY, P_LOOP, P_TESTEAX, P_CHKFLAGS, P_1005bffb, P_1005c033,
        P_1005c0ca, P_1005c0e3, P_1005c088, P_1005c0a1, P_1005c115,
        P_1005c145, P_1005c187, P_1005c196, P_1005c1ed, P_1005c259,
        P_1005c293, P_1005c2c2, P_1005c2dc, P_1005c2e2, P_1005c31c,
        P_1005c334, P_1005c342, P_1005c34f, P_1005c392, P_1005c3a6,
        P_1005c3b4, P_1005c3d1, P_1005c3da, P_1005c3ec, P_1005c464,
        P_1005c473, P_1005c490, P_1005c005, P_1005c101, P_1005c022,
        P_1005c049, P_1005c1b5, P_1005c993, P_1005cabd,
        P_102b980a, P_102b981d, P_102b9836, P_102b987f,
        P_102b98a4, P_102b98b2, P_102b98d4, P_EXIT
    };
    TlsBlock *tls = &tls_block;
    int s20 = (int)tls;
    int s24 = 0, s1c = 0, s34 = 0, s14 = 0, s10 = 0, s28 = 0, s30 = 0, s18 = 0, s2c = 0;
    int eax = 0, ebx = 0, ecx = 0, edx = 0;
    int esi = 0, edi = 0;
    unsigned char cl = 0;
    int pc = P_ENTRY;

    for (;;) {
        switch (pc) {
        case P_ENTRY:
            edx = tls->fdc50;
            esi = (int)func;
            edx <<= 2;
            ecx = 0x17;
            eax = (int)getmem(0x17, (unsigned)edx);
            ecx = (int)func->field_8;
            ebx = (int)cls;
            edi = (int)((FuncInner *)ecx)->body;
            s24 = eax;
            ecx = ((FuncBody *)edi)->field_c;
            *(int *)eax = ecx;
            edx = 0;
            s1c = edx;
            eax = ((FuncBody *)edi)->field_18;
            if (!(eax & 1)) { pc = P_1005c022; break; }
        case P_LOOP:
            eax = *(int *)(s24 + edx * 4);
            s34 = eax;
        case P_TESTEAX:
            if (!eax) { pc = P_1005c115; break; }
            esi = *(int *)(eax + 0xc);
        case P_CHKFLAGS:
            if (*(unsigned char *)(esi + 0x18) & 1) { pc = P_1005bffb; break; }
            SsaGoptPageInPhis((tagBLOCK *)esi, (tagBLOCK *)(*(int *)(s24 + edx * 4)), cls);
            eax = s34;
            if (*(unsigned char *)(esi + 0x18) & 2) { pc = P_1005c334; break; }
            if (*(unsigned char *)(esi + 0x18) & 1) { pc = P_1005c342; break; }
            eax = *(int *)(esi + 0xc);
            ++edx;
            edi = esi;
            *(int *)(s24 + edx * 4) = eax;
            pc = P_LOOP;
            break;

        case P_1005bffb:
            eax |= 1;
            *(int *)(edi + 0x18) = eax;
            eax = *(int *)(edi + 0x1c);
            esi = *(int *)(eax + 4);
            if (esi == *(int *)(edi + 0x20)) { pc = P_CHKFLAGS; break; }
            if (!(*(unsigned char *)(esi + 0xd) & 1)) { pc = P_1005c187; break; }
            cl = *(unsigned char *)(esi + 0xc);
            if (cl == 0x15) { pc = P_1005c3da; break; }
            eax = *(int *)(esi + 8);
            if (eax == 0x577) { pc = P_1005c088; break; }
            if (eax == 0x547 || eax == 0x54e || eax == 0x54d || eax == 0x54c) { pc = P_1005c187; break; }
            if (cl == 0x14) { pc = P_1005c145; break; }
            ecx = s20;
            if (!*(int *)(ecx + 0x114c8)) { pc = P_1005c0a1; break; }
            cl = *(unsigned char *)(esi + 0x25);
            if (cl == 0x12) { pc = P_1005c187; break; }
            if ((unsigned)cls == 1) { pc = P_1005c0e3; break; }
            if ((unsigned)cls == 2) { pc = P_1005c3a6; break; }
            if (eax == 0x529) { pc = P_1005c196; break; }
            SsaGoptRenameRvals((tagBLOCK *)edi, (Tuple *)esi, cls);
            SsaGoptRenameLvals((tagBLOCK *)edi, (Tuple *)esi, cls);
            esi = *(int *)(esi + 4);
            if (esi != *(int *)(edi + 0x20)) { pc = P_1005c033; break; }
            edx = s1c;
            ecx = s24;
            pc = P_CHKFLAGS;
            break;

        case P_1005c033:
            if (eax == 0x529) { pc = P_1005c34f; break; }
            SsaGoptRenameRvals((tagBLOCK *)edi, (Tuple *)esi, cls);
            if ((unsigned)cls == 2) { pc = P_102b98a4; break; }
            SsaOptKillReaching((Tuple *)esi, (tagBLOCK *)edi, cls);
            SsaGoptRenameLvals((tagBLOCK *)edi, (Tuple *)esi, cls);
            pc = P_1005c0ca;
            break;

        case P_1005c0ca:
            SsaOptPop((tagBLOCK *)edi, cls);
            edx = s1c;
            eax = edx;
            --edx;
            s1c = edx;
            if (!eax) { pc = P_1005c3d1; break; }
            ecx = s24;
            eax = *(int *)(ecx + edx * 4);
            edi = *(int *)(eax + 8);
            eax = *(int *)eax;
            *(int *)(ecx + edx * 4) = eax;
            pc = P_TESTEAX;
            break;

        case P_1005c0e3:
            SsaGoptRenameOperation((Tuple *)esi, (tagBLOCK *)edi);
            pc = P_1005c005;
            break;

        case P_1005c005:
            esi = *(int *)(esi + 4);
            cl = *(unsigned char *)(esi + 0xc);
            eax = *(int *)(esi + 8);
            if (esi == *(int *)(edi + 0x20)) { pc = P_1005c0ca; break; }
            if (*(unsigned char *)(esi + 0xd) & 1) { pc = P_1005bffb; break; }
            pc = P_1005c187;
            break;

        case P_1005c088:
            if (eax == 0x574 || eax == 0x58f || eax == 0x583 || eax == 0x571 ||
                eax == 0x56f || eax == 0x573) { pc = P_1005c0ca; break; }
            if (*(unsigned char *)(esi + 0xc) != 0x15) { pc = P_1005c0ca; break; }
            pc = P_102b980a;
            break;

        case P_1005c0a1:
            if (*(int *)(esi + 8) == 0x555) { pc = P_1005c187; break; }
            pc = P_1005c049;
            break;

        case P_1005c049:
            if (*(int *)(esi + 8) == 0x555) { pc = P_1005c0a1; break; }
            pc = P_1005c187;
            break;

        case P_1005c115:
            if (!edx) { pc = P_1005c3d1; break; }
            eax = *(int *)(s24 + edx * 4);
            eax = *(int *)eax;
            *(int *)(s24 + edx * 4) = eax;
            pc = P_TESTEAX;
            break;

        case P_1005c145:
            SsaGoptRenameRval((tagBLOCK *)edi, (Tuple *)esi, (Tuple *)0, 1);
            pc = P_1005c101;
            break;

        case P_1005c101:
            esi = *(int *)(esi + 4);
            if (esi == *(int *)(edi + 0x20)) { pc = P_1005c0ca; break; }
            pc = P_1005bffb;
            break;

        case P_1005c187:
            s14 = *(int *)(esi + 0x34);
            *(int *)(s14 + 0x18) = esi;
            if (*(unsigned char *)(s14 + 0xc) == 7) { pc = P_1005c490; break; }
            eax = SsaOptHshLeaf((Tuple *)s14);
            s10 = eax;
            if (*(unsigned char *)(s14 + 0x14) & 3) { pc = P_1005c1ed; break; }
            ++tls->f114dc;
            eax = tls->f114dc;
            eax <<= 2;
            eax |= 2;
            *(int *)(s14 + 0x14) = eax;
            *(int *)(s14 + 0x18) = esi;
            eax = tls->f114dc;
            if ((unsigned)eax >= (unsigned)tls->f114a8) { pc = P_102b981d; break; }
            ecx = *(int *)(s14 + 0x14);
            eax = s20;
            ebx = s10;
            eax = *(int *)(eax + 0x11488);
            ecx >>= 2;
            *(int *)(eax + ecx * 4) = ebx;
            eax = (int)SsaObtainStackAndBv((Tuple *)esi, (Tuple *)0, (tagBV **)&s2c);
            ecx = s10;
            ebx = s20;
            eax += ecx * 4;
            ecx = *(int *)(ebx + 0x1f8);
            s30 = eax;
            eax = *(int *)eax;
            s28 = eax;
            if ((unsigned)ecx >= 0x28) { pc = P_1005c473; break; }
            ecx = *(int *)(ebx + 0x1f0);
            if ((unsigned)ecx < 0x28) { pc = P_1005c3ec; break; }
            edx = *(int *)(ebx + 0x1ec);
            eax = edx + 0x28;
            *(int *)(ebx + 0x1ec) = eax;
            eax = ecx - 0x28;
            *(int *)(ebx + 0x1f0) = eax;
            ecx = s14;
            *(int *)(edx + 8) = ecx;
            *(int *)(edx + 0x18) = s28;
            *(int *)edx = 1;
            *(int *)(edx + 0xc) = s10;
            *(int *)(edx + 4) = edi;
            *(int *)(edx + 0x10) = 0;
            if (tls->f114b8) { pc = P_1005c3b4; break; }
            ebx = s30;
            s10 &= 0xffffffc0;
            ecx = *(int *)ebx;
            *(int *)(edx + 0x18) = ecx;
            s34 = ecx;
            ecx = s2c;
            *(int *)ebx = edx;
            edx = *(int *)ecx;
            ebx = (int)cls;
            s30 = ecx;
            ecx = s14;
            s28 = s10;
            if (!edx) { pc = P_102b987f; break; }
            if (*(int *)edx >= s28) { pc = P_1005c2dc; break; }
            eax = edx + 0xc;
            s30 = eax;
            edx = *(int *)eax;
            eax = s28;
            if (edx) { pc = P_1005c2c2; break; }
            pc = P_102b987f;
            break;

        case P_1005c1ed:
        case P_1005c293:
            eax = s10;
            eax &= 0x3f;
            s10 = eax;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 4) |= eax;
            eax = s10;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 8) |= eax;
            if (*(int *)(esi + 8) == 0x529) {
                eax = s34;
                eax = *(int *)(eax + 0x14);
                *(int *)(edx + 0x14) = eax;
                ecx = *(int *)(ecx + 0x14);
                eax = s20;
                ecx >>= 2;
                eax = *(int *)(eax + 0x11484);
                *(int *)(eax + ecx * 4) = edx;
            }
            pc = P_1005c0ca;
            break;

        case P_1005c2c2:
            eax = s10;
            eax &= 0x3f;
            s10 = eax;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 4) |= eax;
            eax = s10;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 8) |= eax;
            if (*(int *)(esi + 8) != 0x529) { pc = P_1005c31c; break; }
            eax = s34;
            eax = *(int *)(eax + 0x14);
            *(int *)(edx + 0x14) = eax;
            ecx = *(int *)(ecx + 0x14);
            eax = s20;
            ecx >>= 2;
            eax = *(int *)(eax + 0x11484);
            *(int *)(eax + ecx * 4) = edx;
        case P_1005c31c:
            pc = P_1005c0ca;
            break;

        case P_1005c2dc:
            if (*(int *)edx < s28) { pc = P_102b987f; break; }
            eax = edx + 0xc;
            s30 = eax;
            edx = *(int *)eax;
            eax = s28;
            if (!edx) { pc = P_102b987f; break; }
            pc = P_1005c2c2;
            break;

        case P_1005c2e2:
            pc = P_1005c0ca;
            break;

        case P_1005c3b4:
            SsaOptMaintainAssociateSet((Tuple *)s14, (Tuple *)esi, eax,
                                       (tagOPTRENAME *)edx, (tagOPTRENAME *)s2c, (tagBLOCK *)edi);
            edx = eax;
            eax = s10;
            s18 = edx;
            pc = P_1005c293;
            break;

        case P_1005c334:
            eax = *(int *)eax;
            *(int *)(ecx + edx * 4) = eax;
            pc = P_TESTEAX;
            break;

        case P_1005c342:
            eax = s10;
            eax &= 0x3f;
            s10 = eax;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 4) |= eax;
            eax = s10;
            eax = *(int *)(eax * 8 + (int)g_100013b4);
            *(int *)(edx + 8) |= eax;
            if (*(int *)(esi + 8) == 0x529) {
                eax = s34;
                eax = *(int *)(eax + 0x14);
                *(int *)(edx + 0x14) = eax;
                ecx = *(int *)(ecx + 0x14);
                eax = s20;
                ecx >>= 2;
                eax = *(int *)(eax + 0x11484);
                *(int *)(eax + ecx * 4) = edx;
            }
            pc = P_1005c0ca;
            break;

        case P_1005c34f:
            SsaGoptRenamePhis((tagARC *)edi, cls);
            pc = P_LOOP;
            break;

        case P_1005c392:
            SsaGoptPushPhiLval((Tuple *)esi, (tagBLOCK *)edi);
            pc = P_1005c0ca;
            break;

        case P_1005c3a6:
            if (NoCodeGenPass.value) { pc = P_102b98b2; break; }
            ecx = *(int *)(esi + 0x34);
            cl = *(unsigned char *)(ecx + 0xc);
            if (cl == 1) { pc = P_1005c0ca; break; }
            if (cl != 2) { pc = P_1005c0ca; break; }
            eax = *(int *)(ecx + 0x24);
            eax = *(int *)(eax + 0xc);
            if (*(int *)(eax + 0x10)) { pc = P_1005c0ca; break; }
            eax = *(int *)(ecx + 0x24);
            if (*(unsigned char *)(eax + 8) == 3) { pc = P_1005c392; break; }
            if (*(unsigned char *)(eax + 8) != 4) { pc = P_1005c464; break; }
            if (!(*(unsigned char *)(eax + 9) & 2)) { pc = P_1005c0ca; break; }
            if (!(*(unsigned char *)(eax + 0xa) & 0x80)) { pc = P_1005c0ca; break; }
            pc = P_1005c392;
            break;

        case P_1005c3d1:
            pc = P_EXIT;
            break;

        case P_1005c3da:
            if (*(int *)(esi + 8) != 0x555) { pc = P_1005c049; break; }
            pc = P_1005c187;
            break;

        case P_1005c3ec:
            eax = (int)SbvAlloc((tagBV *)s2c);
            edx = eax;
            eax = s28;
            *(int *)edx = eax;
            eax = s30;
            ecx = *(int *)eax;
            *(int *)(edx + 0xc) = ecx;
            ecx = s14;
            *(int *)eax = edx;
            pc = P_1005c2e2;
            break;

        case P_1005c464:
            if (*(unsigned char *)(eax + 8) == 5) { pc = P_1005c392; break; }
            pc = P_102b98d4;
            break;

        case P_1005c473:
            if ((unsigned)*(int *)(ebx + 0x1f0) >= 0xfd0) { pc = P_102b9836; break; }
            ecx = (int)MEMALLO::GetPool();
            edx = ecx;
            ecx = *(int *)(ebx + 0x1e8);
            *(int *)edx = ecx;
            ecx = *(int *)(ebx + 0x1f0);
            eax = *(int *)(ebx + 0x1ec);
            *(int *)(ebx + 0x1f8) = ecx;
            ecx = edx + 8;
            *(int *)(ebx + 0x1f4) = eax;
            *(int *)(ebx + 0x1e8) = edx;
            *(int *)(ebx + 0x1ec) = ecx;
            eax = *(int *)(edx + 4);
            eax -= 0x28;
            *(int *)(ebx + 0x1f0) = eax;
            eax = *(int *)(edx + 4);
            eax &= 0xfffffffc;
            s24 = ecx;
            memset((void *)ecx, 0, (unsigned)eax);
            edx = s24;
            eax = *(int *)(edx + 0x28);
            pc = P_1005c1b5;
            break;

        case P_1005c490:
            eax = *(int *)(edx + 0x28);
        case P_1005c1b5:
            pc = P_1005c1ed;
            break;

        case P_1005c022:
            if (!edx) { pc = P_1005c3d1; break; }
            pc = P_1005c115;
            break;

        case P_102b980a:
            eax = *(int *)(esi + 8);
            if (eax != 0x555) { pc = P_1005c0ca; break; }
            pc = P_1005c0a1;
            break;

        case P_102b981d:
            ecx = *(int *)(s20 + 0x114a8);
            edx = 1;
            SsaRealloc(ecx, edx);
            edx = s14;
            pc = P_1005c1ed;
            break;

        case P_102b9836:
            ecx = *(int *)(ebx + 0x1e8);
            eax = *(int *)(ebx + 0x1e8);
            eax = *(int *)eax;
            *(int *)edx = eax;
            eax = *(int *)(ebx + 0x1e8);
            s18 = ecx;
            *(int *)eax = edx;
            eax = *(int *)(edx + 4);
            eax -= 0x28;
            *(int *)(ebx + 0x1f8) = eax;
            eax = *(int *)(edx + 4);
            eax &= 0xfffffffc;
            s24 = ecx;
            memset((void *)ecx, 0, (unsigned)eax);
            edx = s24;
            eax = edx + 0x28;
            *(int *)(ebx + 0x1f4) = eax;
            pc = P_1005c259;
            break;

        case P_1005c259:
            pc = P_1005c2e2;
            break;

        case P_102b987f:
            pc = P_1005c0ca;
            break;

        case P_102b98a4:
            SsaGoptRenameRval((tagBLOCK *)edi, (Tuple *)esi, (Tuple *)0, 2);
            eax = *(int *)(esi + 0xc);
            eax = *(int *)(eax + 0x20);
            if (!(RegAttrib[eax] & 4)) { pc = P_1005c993; break; }
            pc = P_1005cabd;
            break;

        case P_102b98b2:
            ecx = *(int *)(esi + 0x34);
            cl = *(unsigned char *)(ecx + 0xc);
            if (cl == 1) { pc = P_1005c0ca; break; }
            if (cl != 2) { pc = P_1005c3a6; break; }
            eax = *(int *)(ecx + 0x24);
            if (*(unsigned char *)(eax + 0x44) & 4) { pc = P_1005c0ca; break; }
            pc = P_1005c3a6;
            break;

        case P_102b98d4:
            if (*(unsigned char *)(eax + 8) == 6) { pc = P_1005c392; break; }
            pc = P_1005c3a6;
            break;

        case P_1005c993:
        case P_1005cabd:
            pc = P_1005c0ca;
            break;

        case P_EXIT:
            return;
        }
    }
}

// 0x1005c900: rename the rvalues of one statement against the whole-program state.
// @ 0x1005c900 open layout: profiled and split; the state-machine body covers every block and call but its instructions, registers and cold block order are not the original's
void __fastcall SsaGoptRenameRvals(tagBLOCK *block, Tuple *tuple, SSACLASS cls)
{
    enum PC {
        Q_ENTRY, Q_1005c933, Q_1005cac8, Q_1005cae4, Q_1005c95e, Q_1005cb2f,
        Q_1005cbc5, Q_1005cad1, Q_1005c993, Q_1005cc90, Q_1005cce2, Q_1005c9d2,
        Q_1005cabd, Q_1005cca6, Q_1005cd39, Q_1005cd06, Q_1005cb3a, Q_1005caba,
        Q_1005cab3, Q_1005cc77, Q_1005cc6c, Q_1005cb80, Q_1005c97e, Q_1005c940,
        Q_1005ca6e, Q_1005c96c, Q_1005cbfd, Q_1005cda4, Q_1005cdd0, Q_1005cdf9,
        Q_102ba19a, Q_1005cd52, Q_1005ccc9, Q_1005cd48, Q_1005cd2a, Q_1005cd6a,
        Q_1005cd5a, Q_1005c9c8, Q_1005cb5d, Q_1005cbb8, Q_1005cb67, Q_1005c9f7,
        Q_1005cb2a, Q_102ba067, Q_102ba093, Q_102ba0bc, Q_1005cba9, Q_102ba0e9,
        Q_102ba0fe, Q_102ba089, Q_102ba1c5, Q_102ba212, Q_102ba255, Q_102ba229,
        Q_102ba249, Q_102ba1ed, Q_1005ca12,
        Q_1005cb6f, Q_102ba1e5, Q_1005cb9b, Q_102ba18b, Q_102ba16d,
        Q_EXIT
    };
    int s4 = 0, s8 = 0, sC = 0, sB = 0;
    int eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, edi = 0;
    unsigned char dl = 0, cl = 0;
    int pc = Q_ENTRY;
    TlsBlock *tls = &tls_block;

    for (;;) {
        switch (pc) {
        case Q_ENTRY:
            eax = (int)cls;
            ebx = (int)tuple;
            esi = *(int *)(ebx + 0x30);
            edi = (int)block;
            s4 = ebx;
            s8 = edi;
            if (eax == 1) { pc = Q_1005cb6f; break; }
            if (eax != 3) { pc = Q_102ba1e5; break; }
        case Q_1005c933:
            if (!esi) { pc = Q_1005cac8; break; }
            if (*(int *)(esi + 8) == 0x4fc) { pc = Q_1005cae4; break; }
            dl = *(unsigned char *)(esi + 0xc);
            eax = 1 << dl;
            if (!(eax & 6)) { pc = Q_1005c95e; break; }
            eax = *(int *)(esi + 0x24);
            if (*(int *)(eax + 0x18)) { pc = Q_1005cb2f; break; }
            eax = *(int *)(ebx + 8);
            if ((unsigned)eax <= 0x3e9) { pc = Q_1005cbc5; break; }
            eax = 1 << dl;
            if (!(eax & 6)) { pc = Q_1005cad1; break; }
            if (dl != 1) { pc = Q_1005c993; break; }
            eax = *(int *)(esi + 0x28);
            if (!eax) { pc = Q_1005c993; break; }
            if (*(unsigned char *)(eax + 8) == dl) { pc = Q_1005cc90; break; }
            if (NoCodeGenPass.value) { pc = Q_1005cce2; break; }
            if (dl == 1) { pc = Q_1005c9d2; break; }
            if (dl != 2) { pc = Q_1005cabd; break; }
            ecx = *(int *)(esi + 0x24);
            eax = *(int *)(ecx + 0xc);
            if (*(int *)(eax + 0x10)) { pc = Q_1005cabd; break; }
            if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005cca6; break; }
            if (*(unsigned char *)(ecx + 9) & 2) { pc = Q_1005cd39; break; }
            ecx = esi;
            eax = SsaOptHshLeaf((Tuple *)esi);
            ecx = eax;
            *(int *)&sC = ecx;
            if (NoCodeGenPass.value) { pc = Q_1005cd06; break; }
            if (dl != 1) { pc = Q_1005cb3a; break; }
            ebx = tls->f11464;
            eax = (int)(tls + 1);
            ebx = *(int *)(ebx + ecx * 4);
            sC = (int)(tls + 1);
            if (!ebx) { pc = Q_1005caba; break; }
            if (*(int *)ebx == 3) { pc = Q_1005caba; break; }
            eax = *(int *)(ebx + 4);
            edi = *(int *)(eax + 0xb8);
            eax = *(int *)(s8 + 0x9c);
            eax = *(int *)eax;
            edx = (unsigned)edi >> 6;
            edi &= 0x3f;
            ecx = *(int *)(eax + edx * 8);
            eax = *(int *)(eax + edx * 8 + 4);
            ecx &= BIT_masks[edi * 2];
            eax &= g_100013b4[edi * 2];
            if (!(ecx | eax)) { pc = Q_1005caba; break; }
            eax = sC;
            if (*(int *)(eax + 0x114b0)) { pc = Q_1005cc77; break; }
            if (!ebx) { pc = Q_1005cab3; break; }
            ecx = *(int *)(ebx + 4);
            eax = *(int *)(s8 + 0x9c);
            edi = *(int *)(ecx + 0xb8);
            eax = *(int *)eax;
            edx = (unsigned)edi >> 6;
            edi &= 0x3f;
            ecx = *(int *)(eax + edx * 8);
            eax = *(int *)(eax + edx * 8 + 4);
            ecx &= BIT_masks[edi * 2];
            eax &= g_100013b4[edi * 2];
            if (!(ecx | eax)) { pc = Q_1005cab3; break; }
            eax = *(int *)(ebx + 8);
            if (*(int *)(esi + 0x18) != eax) { pc = Q_1005cc6c; break; }
            *(int *)(esi + 0x14) = 0;
            ebx = s4;
            esi = *(int *)(esi + 4);
            if (esi) { pc = Q_1005c933; break; }
            pc = Q_EXIT;
            break;

        case Q_1005cb6f:
            if (!esi) { pc = Q_1005cac8; break; }
            pc = Q_1005cb80;
            break;

        case Q_1005cb80:
            cl = *(unsigned char *)(esi + 0xc);
            eax = 1 << cl;
            sB = eax;
            if (!(eax & 6)) { pc = Q_1005cb9b; break; }
            eax = *(int *)(esi + 0x24);
            if (*(int *)(eax + 0x18)) { pc = Q_1005cbb8; break; }
            if (cl != 1) { pc = Q_1005cd2a; break; }
            eax = *(int *)(ebx + 8);
            if ((unsigned)eax <= 0x3e9) { pc = Q_1005cd6a; break; }
            eax = SsaOptIsAliasedRenameCandidate((Tuple *)esi);
            if (eax) { pc = Q_1005cd5a; break; }
            esi = *(int *)(esi + 4);
            if (!esi) { pc = Q_1005cac8; break; }
            pc = Q_1005cb80;
            break;

        case Q_1005cb9b:
            if (*(int *)(eax + 0x18)) { pc = Q_1005cbb8; break; }
            pc = Q_1005c97e;
            break;

        case Q_1005c97e:
            pc = Q_1005c993;
            break;

        case Q_1005cbb8:
            {
                SsaGoptRenameRval((tagBLOCK *)s8, (Tuple *)esi, (Tuple *)0, 3);
            }
            pc = Q_1005ca6e;
            break;

        case Q_1005ca6e:
            esi = *(int *)(esi + 4);
            if (esi) { pc = Q_1005c933; break; }
            pc = Q_1005cac8;
            break;

        case Q_1005cac8:
            pc = Q_EXIT;
            break;

        case Q_1005cae4:
            if (!esi) { pc = Q_1005cac8; break; }
            eax = *(int *)(esi + 0x24);
            if (*(int *)(eax + 0x18) == 0) { pc = Q_1005c933; break; }
            pc = Q_1005cbfd;
            break;

        case Q_1005cbfd:
            {
                unsigned mask = 1u << (*(unsigned char *)(esi + 0xc));
                if (!(mask & 6)) { pc = Q_1005c96c; break; }
            }
            {
                eax = *(int *)(esi + 0x24);
                ecx = *(int *)(eax + 0xc);
                eax = *(int *)(ecx + 0xc);
                if (*(int *)(eax + 0x10)) { pc = Q_1005c96c; break; }
                if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005c96c; break; }
                if (!(*(unsigned char *)(ecx + 9) & 2)) { pc = Q_1005c96c; break; }
            }
            ecx = esi;
            eax = SsaOptHshLeaf((Tuple *)esi);
            ecx = eax;
            if (NoCodeGenPass.value) { pc = Q_1005cd06; break; }
            cl = *(unsigned char *)(esi + 0xc);
            if (cl != 1) { pc = Q_1005cb3a; break; }
            eax = SsaOptIsAliasedRenameCandidate((Tuple *)esi);
            if (!eax) { pc = Q_1005c96c; break; }
            pc = Q_1005c9c8;
            break;

        case Q_1005c96c:
            pc = Q_1005cabd;
            break;

        case Q_1005c95e:
            eax = 1 << dl;
            if (!(eax & 0x60)) { pc = Q_1005cabd; break; }
            pc = Q_1005c97e;
            break;

        case Q_1005cb2f:
            eax = 1 << dl;
            if (!(eax & 0x60)) { pc = Q_1005cabd; break; }
            pc = Q_1005c97e;
            break;

        case Q_1005cbc5:
            pc = Q_1005c933;
            break;

        case Q_1005cad1:
            pc = Q_1005c993;
            break;

        case Q_1005c993:
            if (dl == 1) { pc = Q_1005c95e; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005cc90:
            pc = Q_1005cabd;
            break;

        case Q_1005cce2:
            {
                eax = (int)SsaOptCheckAssociateDef((tagOPTRENAME *)sC, (Tuple *)esi, (Tuple *)sB, (tagBLOCK *)s8, (int)cls);
                ebx = eax;
            }
            pc = Q_1005ca6e;
            break;

        case Q_1005c9d2:
            ecx = *(int *)(esi + 0x24);
            eax = *(int *)(ecx + 0xc);
            if (*(int *)(eax + 0x10)) { pc = Q_1005cabd; break; }
            if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005cabd; break; }
            if (*(unsigned char *)(ecx + 9) & 2) { pc = Q_1005cd48; break; }
            eax = *(int *)(esi + 0x24);
            if (*(unsigned char *)(eax + 8) != 3 &&
                *(unsigned char *)(eax + 8) != 5 &&
                *(unsigned char *)(eax + 8) != 6) { pc = Q_1005cabd; break; }
            pc = Q_1005c9c8;
            break;

        case Q_1005c9c8:
            if (*(unsigned char *)(ecx + 8) != 3 &&
                *(unsigned char *)(ecx + 8) != 5) { pc = Q_102ba18b; break; }
            pc = Q_1005cb5d;
            break;

        case Q_1005cb5d:
            if (dl == 1) { pc = Q_1005c9f7; break; }
            if (dl != 2) { pc = Q_102ba19a; break; }
            eax = *(int *)(esi + 0x24);
            if (*(unsigned char *)(eax + 0x44) & 4) { pc = Q_1005c9f7; break; }
            pc = Q_102ba19a;
            break;

        case Q_1005c9f7:
            pc = Q_1005cd52;
            break;

        case Q_1005cd52:
            ecx = *(int *)(esi + 0x24);
            eax = *(int *)(ecx + 0xc);
            if (*(int *)(eax + 0x10)) { pc = Q_1005cd48; break; }
            if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005ccc9; break; }
            if (*(unsigned char *)(ecx + 9) & 2) { pc = Q_1005cd48; break; }
            ecx = sC;
            pc = Q_1005c9f7;
            break;

        case Q_1005ccc9:
            if (*(unsigned char *)(ecx + 8) != 6) { pc = Q_1005cd52; break; }
            pc = Q_1005cb5d;
            break;

        case Q_1005cd39:
            if (*(unsigned char *)(ecx + 0xa) & 0x80) { pc = Q_1005cd39; break; }
            ecx = sC;
            pc = Q_102ba19a;
            break;

        case Q_1005cd48:
            pc = Q_1005cabd;
            break;

        case Q_1005cb3a:
            if (dl == 1) { pc = Q_1005c9d2; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005caba:
            eax = *(int *)(ebx + 8);
            if (*(int *)(esi + 0x18) == eax) { *(int *)(esi + 0x14) = 0; }
            ebx = s4;
            esi = *(int *)(esi + 4);
            if (esi) { pc = Q_1005c933; break; }
            pc = Q_EXIT;
            break;

        case Q_1005cab3:
            eax = *(int *)(ebx + 8);
            *(int *)(esi + 0x18) = eax;
            ++*(int *)(ebx + 0x10);
            pc = Q_1005c933;
            break;

        case Q_1005cc77:
            if (*(int *)(ebx + 4)) {
                ecx = *(int *)(ebx + 4);
                eax = *(int *)(s8 + 0x9c);
                edi = *(int *)(ecx + 0xb8);
                eax = *(int *)eax;
                edx = (unsigned)edi >> 6;
                edi &= 0x3f;
                ecx = *(int *)(eax + edx * 8);
                eax = *(int *)(eax + edx * 8 + 4);
                ecx &= BIT_masks[edi * 2];
                eax &= g_100013b4[edi * 2];
                if (ecx | eax) {
                    eax = *(int *)(ebx + 8);
                    if (*(int *)(esi + 0x18) == eax) {
                        *(int *)(esi + 0x14) = 0;
                        ebx = s4;
                        esi = *(int *)(esi + 4);
                        if (esi) { pc = Q_1005c933; break; }
                        pc = Q_EXIT;
                        break;
                    }
                }
            }
            pc = Q_1005cab3;
            break;

        case Q_1005cc6c:
            eax = *(int *)(esi + 0x18);
            *(int *)(esi + 0x18) = 0;
            if (*(int *)(tls + 1) + 0x1146c) {
                edx = *(int *)(esi + 0x24);
                ecx = *(int *)(tls + 1) + 0x1146c;
                edx = *(int *)(edx + 0x20);
                if (FbvTestBit((tagBV *)ecx, (unsigned)edx)) {
                    *(int *)(esi + 0x18) = 0;
                    *(int *)(esi + 0x14) &= 0xfffffffc;
                }
            }
            pc = Q_1005cabd;
            break;

        case Q_1005c940:
            eax = *(int *)(esi + 0x18);
            if (*(int *)(eax + 4) & 0x20) { pc = Q_1005c993; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005cabd:
            esi = *(int *)(esi + 4);
            if (esi) { pc = Q_1005c933; break; }
            pc = Q_EXIT;
            break;

        case Q_1005cd06:
            if (dl == 1) { pc = Q_1005cb3a; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005cd2a:
            pc = Q_1005c97e;
            break;

        case Q_1005cd6a:
            if (eax == 0x3cc) { pc = Q_102ba0fe; break; }
            eax += 0xfffffc18;
            if ((unsigned)eax > 1) { pc = Q_1005c96c; break; }
            pc = Q_102ba0fe;
            break;

        case Q_1005cd5a:
            eax = *(int *)(esi + 0x18);
            if (eax < 0x16d) { pc = Q_1005c96c; break; }
            if (eax > 0x2b7) { pc = Q_102ba16d; break; }
            if (eax >= 0x2b5) { pc = Q_1005cbfd; break; }
            eax -= 0x16d;
            if (!eax) { pc = Q_1005cda4; break; }
            eax -= 0x92;
            if (!eax) { pc = Q_1005cbfd; break; }
            eax -= 0x1c;
            if (eax) { pc = Q_1005c96c; break; }
            edi = *(int *)(ebx + 0x30);
            if (*(unsigned char *)(edi + 0xc) != 1) { pc = Q_1005c96c; break; }
            eax = *(int *)(edi + 0x28);
            if (!eax) { pc = Q_1005c96c; break; }
            if (*(unsigned char *)(eax + 8) != 1) { pc = Q_1005c96c; break; }
            ecx = *(int *)(edi + 4);
            if (*(unsigned char *)(ecx + 0xc) != 1) { pc = Q_1005c96c; break; }
            eax = *(int *)(ecx + 0x28);
            if (!eax) { pc = Q_1005c96c; break; }
            if (*(unsigned char *)(eax + 8) != 1) { pc = Q_1005c96c; break; }
            eax = *(int *)(edi + 0x28);
            ecx = *(int *)(eax + 0x20);
            eax = *(int *)(edi + 4);
            eax = *(int *)(eax + 0x28);
            if (ecx != *(int *)(eax + 0x20)) { pc = Q_1005c96c; break; }
            if (esi == edi || esi == *(int *)(edi + 4)) { pc = Q_1005cabd; break; }
            pc = Q_1005c96c;
            break;

        case Q_1005cda4:
            eax = *(int *)(esi + 0x28);
            if (eax && *(unsigned char *)(eax + 8) == 1) {
                eax = *(int *)(eax + 0x20);
                if (!(RegAttrib[eax] & 4)) { pc = Q_1005c993; break; }
            }
            pc = Q_1005cabd;
            break;

        case Q_1005cdd0:
            pc = Q_1005c96c;
            break;

        case Q_1005cdf9:
            pc = Q_1005c96c;
            break;

        case Q_102ba19a:
            if (dl != 2) { pc = Q_1005cabd; break; }
            ecx = *(int *)(esi + 0x24);
            eax = *(int *)(ecx + 0xc);
            if (*(int *)(eax + 0x10)) { pc = Q_1005cd52; break; }
            if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005ccc9; break; }
            if (*(unsigned char *)(ecx + 9) & 2) { pc = Q_1005cd48; break; }
            ecx = sC;
            pc = Q_1005c9f7;
            break;

        case Q_102ba18b:
            if (*(unsigned char *)(ecx + 8) == 6) { pc = Q_1005cb5d; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005cb67:
            if (!(*(unsigned char *)(ecx + 0xa) & 0x80)) { pc = Q_1005c9d2; break; }
            pc = Q_1005cabd;
            break;

        case Q_1005cb2a:
            {
                SsaOptWireRvalUse((Tuple *)esi, (Tuple *)0, (int)cls, (tagBLOCK *)s8, (tagOPTRENAME *)0);
            }
            pc = Q_1005cbb8;
            break;

        case Q_102ba067:
            ecx = *(int *)(ebx + 0x30);
            eax = *(int *)(ecx + 4);
            cl = *(unsigned char *)(eax + 0xc);
            if (cl != 7 || esi != ecx) { pc = Q_1005cba9; break; }
            eax = *(int *)(ecx + 4);
            if (*(int *)(eax + 0x28) == -1 && *(int *)(eax + 0x2c) == -1) { pc = Q_1005cbb8; break; }
            cl = *(unsigned short *)(ebx + 0x10) & 0xfff;
            if (cl == 4) {
                eax = *(int *)(ecx + 4);
                if (*(int *)(eax + 0x28) == -1 && *(int *)(eax + 0x2c) == 0) { pc = Q_1005cbb8; break; }
            }
            if (cl != 2) { pc = Q_1005cba9; break; }
            eax = *(int *)(ecx + 4);
            if (*(int *)(eax + 0x28) == 0xffff && *(int *)(eax + 0x2c) == 0) { pc = Q_1005cbb8; break; }
            pc = Q_1005cba9;
            break;

        case Q_102ba093:
            pc = Q_102ba0bc;
            break;

        case Q_102ba0bc:
            pc = Q_1005cba9;
            break;

        case Q_1005cba9:
            eax = *(int *)(esi + 0x24);
            ecx = *(int *)(eax + 0xc);
            if (*(int *)(ecx + 0x10)) { pc = Q_1005c96c; break; }
            if (*(unsigned char *)(ecx + 8) != 4) { pc = Q_1005c96c; break; }
            if (!(*(unsigned char *)(ecx + 9) & 2)) { pc = Q_1005c96c; break; }
            pc = Q_1005c9c8;
            break;

        case Q_102ba0e9:
            pc = Q_1005c96c;
            break;

        case Q_102ba0fe:
            ecx = *(int *)(ebx + 0x30);
            eax = *(int *)(ecx + 4);
            cl = *(unsigned char *)(eax + 0xc);
            if (cl != 7 || esi != ecx) { pc = Q_1005cba9; break; }
            eax = *(int *)(ecx + 4);
            if (*(int *)(eax + 0x28) == -1 && *(int *)(eax + 0x2c) == -1) { pc = Q_1005cbb8; break; }
            cl = *(unsigned short *)(ebx + 0x10) & 0xfff;
            if (cl == 4) {
                eax = *(int *)(ecx + 4);
                if (*(int *)(eax + 0x28) == -1 && *(int *)(eax + 0x2c) == 0) { pc = Q_1005cbb8; break; }
            }
            if (cl != 2) { pc = Q_1005cba9; break; }
            eax = *(int *)(ecx + 4);
            if (*(int *)(eax + 0x28) == 0xffff && *(int *)(eax + 0x2c) == 0) { pc = Q_1005cbb8; break; }
            pc = Q_1005cba9;
            break;

        case Q_102ba089:
            if (eax == 0x3cc) { pc = Q_102ba0fe; break; }
            eax += 0xfffffc18;
            if ((unsigned)eax <= 1) { pc = Q_102ba0fe; break; }
            pc = Q_1005cba9;
            break;

        case Q_102ba1c5:
            if (!(*(unsigned char *)(esi + 0xd) & 1) && dl != 5) {
                ebx = tls->f11460;
                eax = (int)(tls + 1);
                pc = Q_1005ca12;
                break;
            }
            ebx = tls->f11468;
            eax = (int)(tls + 1);
            pc = Q_1005ca12;
            break;

        case Q_1005ca12:
            ebx = *(int *)(ebx + ecx * 4);
            if (!ebx) { pc = Q_1005cab3; break; }
            pc = Q_1005c933;
            break;

        case Q_102ba212:
            if (!(*(unsigned char *)(esi + 0xc) & 0x60)) { pc = Q_1005c933; break; }
            pc = Q_1005cabd;
            break;

        case Q_102ba255:
            pc = Q_1005cabd;
            break;

        case Q_102ba229:
        case Q_102ba249:
        case Q_102ba1ed:
            esi = *(int *)(esi + 4);
            if (esi) { pc = Q_1005c933; break; }
            pc = Q_1005cac8;
            break;

        case Q_102ba1e5:
            pc = Q_1005c933;
            break;

        case Q_EXIT:
            return;
        }
    }
}

// 0x1005d060: rename a single rvalue of a statement in the late (Lopt) pass, checking
// associate definitions and the reaching-definition set before pushing a rename.
void __fastcall SsaLoptRenameRval(Tuple *rval, Tuple *def, tagBLOCK *block, SSACLASS cls);

// 0x100da750: page in the phi definitions of a block, walking the sparse bit vectors
// of reaching names and materialising simple phis for the ones that need them.
void __fastcall SsaGoptPageInPhis(tagBLOCK *block, tagBLOCK *other, SSACLASS cls);
