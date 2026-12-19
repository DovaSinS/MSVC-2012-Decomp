#include "tuple.h"
tagSYMBOL *newlabel();

// The label that stands for an inlinee's label in the caller, made on first use.
// @ 0x101a5230 exact
Tuple *PtInlCopyInlineeLabel(Tuple *label)
{
    if (!label->condSetterList)
        label->condSetterList = Tuple::MakeLabel(newlabel());
    return label->condSetterList;
}
