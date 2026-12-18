#include "fleet/p2dpc_s016.h"

class HLSLEmitter : public DPCCodeEmitter {
    void GenDisabledRules();
};

// @ 0x1022f730 open type: the original's push_back uses the $07 TCPoolAllocator specialization; g_10021e10 resolves to 0 in the build
void HLSLEmitter::GenDisabledRules()
{
    text.Append(g_10021e10);
    state->disabledRules->push_back(current);
    text.NewLine();
}
