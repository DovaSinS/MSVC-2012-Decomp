struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    initil *init;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
void obj_initializer(initil *init);

// Writes the initializer of every symbol on the list.
// @ 0x1011edf0 exact
void obj_initsyms(tagSYMLIST *list)
{
    for (; list; list = list->next)
        obj_initializer(list->sym->init);
}
