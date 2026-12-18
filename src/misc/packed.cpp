// Packed-bitwise predicate in misc.obj.
#include "fleet/tuple_s057.h"

// @ 0x101d5ff0 open layout: the original has the xor/eax return-1 block before the range tests; the build places it after
int __fastcall MscIsPackedBitwiseOperationForScalar(Tuple *t)
{
    if ((unsigned short)(*(int *)&t->type & 0xfff) >= 0x10) {
        unsigned op = (unsigned)t->opcode;
        if (op > 0x2e5) {
            if (op < 0xb)
                return 0;
            if (op <= 0xe)
                return 1;
            if (op <= 0x16d)
                return 0;
            if (op <= 0x16f)
                return 1;
            if (op <= 0x2b5)
                return 0;
            if (op <= 0x2b7)
                return 1;
            if (op < 0x34b)
                return 0;
            if (op <= 0x34c)
                return 1;
            op += 0xfffffc18;
            if (op <= 1)
                return 1;
        } else if (op >= 0x2e2) {
            return 1;
        }
    }
    return 0;
}
