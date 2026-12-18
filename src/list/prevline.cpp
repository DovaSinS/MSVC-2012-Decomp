// Previous source line lookup. The original walks a per-thread list of source
// lines, keeping the last visited node in a thread-local slot.
#include "fleet/list_s050.h"

struct PrevLine { unsigned long line; PrevLine *next; };

// @ 0x101ce850 open frame: the TLS write forces fs:[0] and an extra push esi; the original uses fs:[2Ch] with hardcoded offsets
unsigned long LiGetPrevLine(unsigned long line)
{
    PrevLine *head = (PrevLine *)tls_987c;
    if (head->line == line) return head->line - 1;
    PrevLine *p = (PrevLine *)tls_9880;
    if (p->line >= line) p = head;
    while (p->next->line >= line) p = p->next;
    tls_9880 = (tagSYMBOL *)p;
    return p->line;
}
