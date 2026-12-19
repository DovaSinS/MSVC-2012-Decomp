// CodeViewInfo::BinaryAnnotation::SwitchFile (optdbg.obj).
#include "fleet/optdbg_s038.h"

// @ 0x101dced0 forced frame align pad
bool CodeViewInfo::BinaryAnnotation::SwitchFile(unsigned long file)
{
    if (file == field_10)
        return false;
    CodeViewInfo::BinaryAnnotation *self = this;
    self->Encode(5);
    self->Encode(file);
    return true;
}
