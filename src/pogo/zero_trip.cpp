// build: ltcg
// Zero-trip tests and the profile. LgZtripTest1 turns `while (c) body` into `if (c) do body while (c)`, which copies
// the test: what carries a counter in it must then count twice, or the loop has to stay as it is.
#include "zero_trip.h"

// Its body is in pogomd.obj; here it lets the compiler see, as the whole-program build did, that edx survives the call.
__declspec(noinline) int __fastcall PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b || (opcode > 0x150 && opcode <= 0x152);
}

// @ 0x102019c0 exact
int __fastcall PogoAllowZeroTripTest(Tuple *t)
{
    if (t->kind == KIND_PROBE && t->opcode == OPPROBE && (t->probe->type == PROBE_EXCEPT || t->probe->type == PROBE_SWITCH)) {
        PogoPrint(0x7f, "INF:\tZero trip test thwarted due to switch/except probe\n");
        return 0;
    }
    if (t->kind == KIND_PROBE && (t->opcode == OP_573 || t->opcode == OP_56E || t->opcode == OP_571 || t->opcode == OP_57E)) {
        PogoPrint(0x7f, "INF:\tZero trip test thwarted due to EH\n");
        return 0;
    }
    if (t->kind == KIND_INTRINSIC && t->probe && PogoMdIntrinIsCall(t->intrinsic)) {
        PogoPrint(0x7f, "INF:\tZero trip test thwarted due to intrinsic\n");
        return 0;
    }
    if (t->kind == KIND_CALL && t->probe && ((t->probe->flags_49 & CALL_8) || t->probe->indirect))
        return 0;
    return 1;
}
