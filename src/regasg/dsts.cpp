// Assigning registers to the destinations of tuples.
#include "regasg.h"

struct tagBV;
struct tagSBVNEXTPOS { char data[12]; };
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *__fastcall RegFindAssignedReg(tagSYM *);
tagSYM *__fastcall RegAssign(Tuple *, Tuple *);
tagSYM *__fastcall RegGetSubReg(tagSYM *, unsigned, unsigned, unsigned);
void __fastcall RegFixConflict(Tuple *, unsigned long);

// @ 0x101e2dd0 open other: the 0xa case keeps `SbvNextEx` walking until -1 after fixing a conflict, and the
// compiler keeps `t` and the TLS state in different stack slots; the source below is functionally faithful
void __fastcall RegAssignDsts(Tuple *t)
{
    REGSTATE *st = &tls_0;
    for (Tuple *u = *(Tuple **)((char *)t + 0x34); u; u = u->next) {
        if (u->kind == 1) {
            tagSYM *sym = (tagSYM *)u->field_28;
            if (sym->field_8 == 1) {
                tagSYM *cls = (tagSYM *)sym->field_c;
                unsigned long reg = cls->field_20;
                if (reg < 0x160) {
                    tagSYM *held = st->regmap[reg];
                    if (held && held->field_8 == 3 && held->field_18) {
                        RegFixConflict(t, reg);
                        cls = (tagSYM *)sym->field_c;
                    }
                    tagSYM *dst = (tagSYM *)u->field_24;
                    if (dst->field_8 != 1)
                        st->regmap[reg] = cls;
                }
            } else {
                tagSYM *assigned = RegFindAssignedReg(sym);
                if (assigned == (tagSYM *)st->temp) {
                    assigned = RegAssign(t, u);
                    tagSYM *dst = (tagSYM *)u->field_24;
                    unsigned long wide = dst->field_28 * 8;
                    unsigned long narrow = (*(unsigned short *)((char *)u + 0x10) & 0xfff) * 8;
                    u->field_28 = (int)RegGetSubReg(assigned, 0, narrow, wide);
                }
            }
        } else if (u->kind == 0xa) {
            tagBV *bv = *(tagBV **)((char *)u + 0x24);
            tagSBVNEXTPOS pos;
            for (unsigned long reg = SbvNextEx(bv, &pos); reg != -1; reg = SbvNextEx(0, &pos)) {
                if (reg < 0x160) {
                    tagSYM *held = st->regmap[reg];
                    if (held && held->field_8 != 1) {
                        RegFixConflict(t, reg);
                        while (SbvNextEx(0, &pos) != -1)
                            ;
                    }
                }
            }
        }
    }
}
