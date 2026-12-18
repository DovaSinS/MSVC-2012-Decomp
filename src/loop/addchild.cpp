struct tagNATURALLOOP {
    char field_0[8];
    tagNATURALLOOP *sibling;
};

// Appends a loop to a list of sibling loops.
// @ 0x101880e0 forced 0,4,1,2,3,5
void LpAddNewChildLoop(tagNATURALLOOP **list, tagNATURALLOOP *loop)
{
    tagNATURALLOOP *last = 0;
    for (tagNATURALLOOP *l = *list; l; l = l->sibling)
        last = l;
    if (last)
        last->sibling = loop;
    else
        *list = loop;
}
