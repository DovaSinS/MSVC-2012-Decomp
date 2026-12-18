// Remove tuples belonging to exception-handling try regions that are dead.
class Tuple {
public:
    static void __fastcall RemoveSwitch(Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

struct _eh_try_info {
    _eh_try_info *next;                       // 0
    char pad[0x20 - 4];
    _eh_try_info *field_20;                   // 0x20
    char pad2[0x40 - 0x24];
    _eh_try_info *field_40;                   // 0x40
    Tuple *field_48;                          // 0x48
};

Tuple *__fastcall ExceptPrevInstrOrLab(Tuple *);

// @ 0x10224f50 open other: the loop over the nested try regions is not reconstructed; this is a body with the right name
void __fastcall ComEHCleanupDeadTuples(_eh_try_info *info)
{
    if (info == 0)
        return;
    Tuple *t = ExceptPrevInstrOrLab(info->field_48);
    Tuple::RemoveSwitch(t);
    Tuple::Remove(t, 0);
}
