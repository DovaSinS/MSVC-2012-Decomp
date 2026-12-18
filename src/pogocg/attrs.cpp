// Attribute determination (pogocg.obj).
// build: ltcg
#include "pogocg.h"

// String constants of the original, referenced by their addresses.
char g_1003c828[] = " External Pogo thunk for %s:%d";
char g_1003c838[] = " %s probes";
char g_1003c86c[] = " = %s";
char g_100187a0[] = "\n";

// @ 0x10208210 open schedule: compiler hoists cmp [PogoMasterFlag],1 before loading edge->info->sym (cmp is at +b in ours, +6 in original, 231 vs 233 bytes)
void __fastcall PogoCgDetermineAttributes()
{
    tagCALLGRAPHCALLSITE *edge = (tagCALLGRAPHCALLSITE *)g_103fa200->callees;
    tagSYMBOL *sym;
    for (; edge; edge = edge->next) {
        sym = (tagSYMBOL *)edge->field_8;
        sym->field_c7 = *(unsigned *)((char *)sym->field_8+8);
        if (PogoMasterFlag.value == 1) {
            unsigned f = sym->flags_ae >> 12 & 1;
            if (!f)
                sym->field_cb = sym->field_c7;
            unsigned char set = (f != 0);
            *(unsigned short *)((char *)sym+0xe7) = set;
            *(unsigned *)((char *)sym+0x44) = 0;
        }
    }
    if (PogoLogFile.value == 0) return;
    tagCALLGRAPHNODE *n = CGnodes.value;
    if (!n) return;
    for (; n; n = n->next) {
        char *name = (char *)und_name_aux(n->sym, 0, 1);
        PogoPrint(0x86, g_1003c828, name, *(unsigned *)((char *)n+0xcf));
        if (n->field_c7)
            PogoPrint(0x86, g_1003c838, n->field_c7, n->field_cb);
        if (PogoMasterFlag.value == 1)
            PogoPrint(0x86, g_1003c86c, PogoProbeFlavorNames[n->field_e7]);
        PogoPrint(0x86, g_100187a0);
    }
}
