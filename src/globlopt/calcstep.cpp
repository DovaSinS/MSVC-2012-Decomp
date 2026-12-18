// Deriving the direction and step of an induction variable.
#include "tuple.h"

struct tagLOOP;
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);

// @ 0x1015af40 open schedule: the original routes the direction and step through al/bl with a signed 64-bit adc/neg comparison and keeps the result in edi; the build picks other registers.
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step,
                                         Tuple **out, Tuple *a, Tuple *b, tagLOOP *loop)
{
    unsigned char direction = 1;
    unsigned char stepValue = 0;
    Tuple *result = 0;
    if (a && LoptIsRegionConstant(a)) {
        result = LoptCalcRegionConstantValue(a, loop);
        if (result->kind == 7) {
            int low = (int)result->reg;
            int high = result->field_2c;
            if (b->opcode == 0x52d) {
                if (high < 0 || (high == 0 && low < 0))
                    direction = 0;
            } else {
                if (high > 0 || (high == 0 && low > 0))
                    direction = 0;
                else if (high < 0 || (high == 0 && low < 0))
                    stepValue = 1;
            }
            if (high != 0 || low != 0)
                stepValue = 1;
        } else {
            result = 0;
        }
    }
    *dir = direction;
    *step = stepValue;
    *out = result;
}
