// Encoder: mainstream assembly pass over the instruction stream.
#include "encode.h"
#include "fleet/tuple_s085.h"

unsigned __fastcall MapOpcode(unsigned op);

// @ 0x101c1e40 open frame: the original reserves a 0x14-byte frame and saves ebx/esi/edi; the build keeps everything in registers
void __fastcall EncMainstreamAsm(tagFUNC *func)
{
    if (!func || !func->inner)
        return;
    tagINSTRHEAD *list = func->inner->list;
    if (!list)
        return;
    tagINSTR *instr = list->head;
    tagINSTR *last = list->head;
    if (instr == last)
        return;
    unsigned flags = func->field_48 & 0x400;
    while (instr != last) {
        if (instr->opcode == 0x555) {
            tagINSTR *rewritten = instr->next;
            if (rewritten) {
                if (flags && rewritten->opcode == 0x509) {
                    rewritten->opcode = MapOpcode(0x4f7);
                }
                Tuple *chain = (Tuple *)rewritten->next;
                while (chain && chain->kind != 0x15)
                    chain = chain->next;
                Tuple::InlineTupList((Tuple *)instr);
            }
        }
        instr = instr->next;
    }
}
