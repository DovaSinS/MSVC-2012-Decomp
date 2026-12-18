// Removing relocated labels that are no longer used.
#include "tuple.h"

int __fastcall FgCantCoalesceLabel(Tuple *);
unsigned char __fastcall FgCanRemoveLabel(Tuple *);

struct RelocLabel {
    RelocLabel *next;
    Tuple *label;
};

extern __declspec(thread) RelocLabel *tls_dc5c;

// @ 0x10178a60 open schedule: the original pushes ebx first and loops back to the load; the build tests the head at the top of the loop
void __fastcall FgRemoveDeadRelocatedLabels()
{
    while (tls_dc5c) {
        Tuple *label = tls_dc5c->label;
        RelocLabel *next = tls_dc5c->next;
        if (!FgCantCoalesceLabel(label) && FgCanRemoveLabel(label))
            Tuple::RemoveLabel(label);
        tls_dc5c = next;
    }
}
