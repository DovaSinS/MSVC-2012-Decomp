// Reversing a linked list in place (ehexcept.obj).
struct _eh_info;

struct _eh_list {
    _eh_list *next;
    _eh_list *prev;
    _eh_list *tail;
    _eh_info *info;
};

template<class T>
T *MscRevList(T *head)
{
    if (!head)
        return 0;
    T *prev = 0;
    do {
        T *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    } while (head);
    return prev;
}

// @ 0x101ae2a0 forced 0,2,3,4,5,1; speed off
template _eh_list *MscRevList<_eh_list>(_eh_list *);
