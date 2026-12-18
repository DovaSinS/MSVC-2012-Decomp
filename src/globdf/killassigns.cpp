// Global data-flow: kill the assignments that may reach a symbol.
struct tagBV;
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;
    tagSYM *field_10;
    int field_14, field_18, field_1c, field_20;
    int field_24;
    int field_28;
    char field_2c[0x20];
    tagBV *field_4c;
};
#pragma pack(pop)

void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
extern __declspec(thread) tagBV *tls_dd6c;
extern __declspec(thread) tagBV *tls_dd68;
extern __declspec(thread) tagBV *tls_dd64;

// @ 0x101a55d0 forced 0,1,2,9,3/4,5,6,7,8
void __fastcall GdfKillAssigns(tagSYM *a, tagSYM *b)
{
    tagBV *p = a->field_4c;
    if (p) {
        SbvOr(tls_dd6c, p);
        SbvOr(tls_dd68, p);
        SbvMinus(tls_dd64, p);
    }
    tagSYM *head = a->field_c;
    if (head != b) {
        for (tagSYM *s = head; s; s = s->field_10) {
            if (s == a)
                continue;
            if (s->field_28 >= a->field_24 + a->field_28)
                continue;
            if (a->field_28 >= s->field_24 + s->field_28)
                continue;
            GdfKillAssigns(s, head);
        }
    }
}
