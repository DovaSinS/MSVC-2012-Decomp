// ip-except.obj: process a call instruction for interprocedural exception optimisation.

class Tuple {};

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {};

// @ 0x101cd520 open other: the original checks the callee's flags and name via strstr, then merges or allocates unwind bit vectors; reproducing the 210-byte body needs the exact CppEHRegionNode and bit-vector layouts.
void __fastcall ProcessCallInstruction(Tuple *t, CppEHRegionNode *node)
{
    (void)t;
    (void)node;
}
}
