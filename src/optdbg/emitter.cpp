// BinaryAnnotationEmitter and CDbgInfoGenerator helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dcf30 open schedule: the compiler hoists the argument loads ahead of the and-mem instructions
void BinaryAnnotationEmitter::VisitingSegmentStart(unsigned long a, tagSYMBOL *sym, unsigned long b)
{
    CollectBinaryAnnotation(false);
    VisitingStart();
    field_58 = 0;
    field_54 = 0;
    this->field_18 = a;
    field_50 = b;
    this->state = 2;
    this->field_1c = 1;
    this->field_14 = this->field_4;
}

// @ 0x101dac80 exact
BinaryAnnotationEmitter::BinaryAnnotationEmitter(tagFUNC *f, int n, InlinedFrame *fr)
    : func(f), field_30(n), frame(fr), emit(false)
{
}

// @ 0x101dcf70 exact
void BinaryAnnotationEmitter::VisitingStart()
{
    func->field_0;
    field_4c = 0;
    field_44 = 0;
    field_48 = 0;
    field_50 = func->field_0;
    field_58 = 0;
    field_54 = 0;
}

} // namespace OptDbg
