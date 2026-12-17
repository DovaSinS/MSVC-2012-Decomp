// Whole-program alias analysis: intrinsic recognition, cookie inits and restrict dependencies.

class Tuple {
public:
    unsigned char pad_8[8];
    unsigned long opcode;
    unsigned char pad_48[0x48 - 0xc];
    unsigned short word_48;
};

extern int NoCodeGenPass;
extern int PogoMasterFlag;
void __fastcall PogoInlineUndoPartialInlinee(void *);
struct tagCALLGRAPHNODE {
    unsigned char pad_c[0xc];
    tagCALLGRAPHNODE *field_c;
    tagCALLGRAPHNODE *field_0;
    unsigned char pad_b2[0xb2 - 0x14];
    unsigned char flags_b2;
    unsigned char pad_fc[0xfc - 0xb3];
    unsigned long flags_fc;
};
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *);

struct SymForCg {
    unsigned char pad_3b[0x3b];
    unsigned short word_3b;
};
int __fastcall MscCorManagedMemAccessIntrin(unsigned short);
int __fastcall WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, int);

// @ 0x101ecf00 open
// other: 221-byte assembly-conservativeness walker with two nested opcode/argument loops; not attempted.
enum WPA_PHASE { WPAP_BEGIN };
void __fastcall WpaBUMakeAsmConserv(Tuple *t, WPA_PHASE phase) {}

// @ 0x101ed050 open
// regalloc: the original caches kind in esi and keeps word_48 in cx; cl 17 uses edx and reloads the word.
int __fastcall WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int kind)
{
    if (!MscCorManagedMemAccessIntrin(t->word_48))
        return 0;
    if (t->word_48 == 0xba5)
        return kind == 1;
    if (kind != 1)
        return 0;
    int conservative = -(unsigned)NoCodeGenPass;
    conservative = (conservative & 0xfffffffe) + 2;
    return WpaBUTupUsedInRestrictSafeContextOnly(t, 0, conservative, 1) != 0;
}

// @ 0x101ecce0 open
// other: 535-byte restrict-parameter collector; needs the full call/restrict graph and SBV machinery.
void __fastcall WpaBUCollectRestrictParams(Tuple *t) {}

// @ 0x101ecbf0 open
// other: large restrict-dependency walker over the call graph; not attempted.
struct tagFUNC;
void __fastcall WpaBUAddParameterRestrictnessDependencies(tagFUNC *func) {}

// @ 0x101ecfe0 open
// schedule: the original tests the bit before recursion and moves the node load to the loop bottom.
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *node)
{
    node->flags_b2 |= 0x80;
    tagCALLGRAPHNODE *callee = node->field_c;
    while (callee) {
        if (!(callee->flags_b2 & 0x80)) {
            SymForCg *sym = (SymForCg *)*(void **)((char *)callee + 4);
            if ((sym->word_3b & 0x8000) && !(callee->flags_fc & 0x100)) {
                callee->flags_fc &= ~0x100;
                if (PogoMasterFlag == 2)
                    PogoInlineUndoPartialInlinee(sym);
            }
            WpaBUSetCallerInitsCookie(callee);
        }
        callee = callee->field_0;
    }
}
