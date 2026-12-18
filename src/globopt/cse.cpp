class Tuple {
public:
    unsigned char field_0[0x25];
    unsigned char cseState;
};

struct tagGOPTLIST {
    tagGOPTLIST *next;
};

// @ 0x101af1c0 exact
unsigned char GoptMarkNodesDontUse4CSE(Tuple *node, int *)
{
    const unsigned char dontUse = 0x12;
    if (node->cseState != dontUse) {
        node->cseState = dontUse;
        return 0;
    }
    return 1;
}

// @ 0x1015f4d0 exact
int GoptListCount(tagGOPTLIST *list)
{
    int count = 0;
    for (; list; list = list->next)
        ++count;
    return count;
}
