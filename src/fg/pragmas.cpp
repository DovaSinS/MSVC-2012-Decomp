// Whether two tuples have matching pragmas.
#include "fleet/tuple_s012.h"

extern "C" __declspec(noreturn) void __fastcall assert(const char *msg, int line);
extern const char g_10027b48[];
extern int PogoMasterFlag;

// @ 0x101c2050 open layout: the build places the return-1 block after the common return-0
unsigned char __fastcall FgPragmasMatch(Tuple *a, Tuple *b)
{
    switch (a->opcode) {
    case 0x59b:
        if (PogoMasterFlag == 2)
            assert(g_10027b48, 0xed7);
        break;
    case 0x597:
    case 0x59e:
        assert(g_10027b48, 0xed7);
        break;
    case 0x5a0:
        return a->field_28 == b->field_28;
    case 0x595:
        return 1;
    default:
        break;
    }
    return 0;
}
