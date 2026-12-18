// Building flow-graph labels and gotos.
#include "flowblocks.h"

// @ 0x10045790 open frame: every instruction matches except the original's dead push ecx / pop ecx pair
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *sym, tagBLOCK *block)
{
    Tuple *label = Tuple::MakeLabel(sym);
    Tuple::InsertAfter(block->marker, label);
    label->field_28 = (int)block;
    label->line = block->marker->line;
    return label;
}
