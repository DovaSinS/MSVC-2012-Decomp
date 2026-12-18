// Checking that switch tables survive inlining into another module.
struct tagMOD {
    char pad_0[0x394];
    int field_394;
};
struct tagSYMBOL {
    char pad_0[8];
    tagSYMBOL *field_8;
    char pad_c[0x5c - 0xc];
    int flags;
    char pad_60[0x394 - 0x60];
    int field_394;
};

int __fastcall InDPStubProcessing();

// @ 0x101a9bf0 open regalloc: the original keeps s in edx across the call and moves m to esi; this build saves both in esi/edi, and also computes the field_394 test as a boolean expression
int __fastcall ValidateInlineeSwitches(tagMOD *m, tagSYMBOL *s)
{
    if (InDPStubProcessing())
        return 1;
    tagSYMBOL *other = s->field_8;
    if (m == (tagMOD *)other)
        return 1;
    if (!(s->flags & 0x300))
        return 1;
    int diff = other->field_394 ^ m->field_394;
    if (!(diff & 0x2000))
        return 1;
    return 0;
}
