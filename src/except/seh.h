// Exception-handling symbol tables (except.obj).
#pragma once

struct tagSYM { int field_0[8]; unsigned long field_20; };

struct sehSymFilterDef {
    tagSYM *sym;
    sehSymFilterDef *next;
};

struct sehSymFilterDefTab { sehSymFilterDef *buckets[16]; };
