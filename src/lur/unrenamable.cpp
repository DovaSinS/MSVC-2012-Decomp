// Testing whether an induction variable cannot be renamed (lur.obj).
#include "lur.h"
#include "tuple.h"

struct tagSEC;

int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

namespace {

struct SecondaryIV {
    Tuple *primary;                                // 0
    char pad_4[0x10];
    SecondaryIV *next;                             // 0x14
};

struct LurState {
    char pad_0[0x48];
    Tuple *field_48;                               // 0x48
};

} // namespace

// @ 0x1008b300 open layout: the profiled build inverts the leaf-compare branch (je to the secondary-IV call), tests the chain at the top of the loop and merges into the shared epilogue with `inc eax`; this compiler branches past the call, rotates the loop and materialises the return value with xor/inc
int __fastcall LurIsUnrenamableIV(Tuple *t, tagLOOP *loop)
{
    LurState *lur = (LurState *)loop->lur;
    Tuple *candidate = lur->field_48;
    if (candidate && Tuple::CmpLeafs(t, candidate) == 0)
        return 0;
    SecondaryIV *sec = (SecondaryIV *)loop->field_44;
    for (;;) {
        if (!sec)
            return 0;
        if (Tuple::CmpLeafs(t, sec->primary) == 0) {
            if (!LurCanRenameSecondaryIV((tagSEC *)sec))
                return 1;
        }
        sec = sec->next;
    }
}
