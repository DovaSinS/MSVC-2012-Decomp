// Spilling a pseudo-register.
#include "fleet/color_main.h"

// 0x101bb700 SpillPseudo: the compiler mangles the return type as a struct-name back-reference (PAU1@) instead of spelling out PAUtagSYM@@ as the original does; compiler-version difference in name mangling
tagSYM *__fastcall SpillPseudo(tagSYM *sym, tagFUNC *func, GLOBREGLASS_ENUM cls, Tuple *t, tagBV *bv)
{
    (void)sym; (void)func; (void)cls; (void)t; (void)bv; return 0;
}
