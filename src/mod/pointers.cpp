// Repoint the pointers kept in a module after the image has moved.
#include "mod.h"

// @ 0x101d78a0 open regalloc: the deltas and reloaded module pointer are assigned to different registers and stack slots; cl 17 spills one less local than the original.
void ModRepointILPtrs(unsigned long delta)
{
    tagMOD *mod = tls_850;
    int old260 = mod->field_260;
    int old26c = mod->field_26c;
    int old278 = mod->field_278;
    int old284 = mod->field_284;
    int p29c = mod->field_248 + delta;
    int old29c = mod->field_29c;
    int p244 = mod->field_244 + delta;
    int old290 = mod->field_290;
    int p24c = mod->field_24c + delta;
    int old2a8 = mod->field_2a8;

    int p234 = mod->field_234 + delta;
    int p23c = mod->field_23c + delta;
    int p238 = mod->field_238 + delta;
    int p240 = mod->field_240 + delta;
    mod->field_260 = p234;
    int d260 = p234 - old260;
    mod->field_278 = p23c;
    mod->field_284 = p240;
    mod->field_26c = p238;
    int d284 = p240 - old284;
    int d23c = p23c - old278;
    int d238 = p238 - old26c;
    mod->field_29c = p29c;
    int d29c = p29c - old29c;
    mod->field_290 = p244;
    int d290 = p244 - old290;
    int d2a8 = p24c - old2a8;
    mod->field_2a8 = p24c;

    mod->field_25c += d260;
    mod->field_280 += d284;
    mod->field_28c += d290;
    mod->field_274 += d23c;
    mod->field_298 += d29c;
    mod->field_268 += d238;
    mod->field_2a4 += d2a8;
    mod->field_230 = delta;
}
