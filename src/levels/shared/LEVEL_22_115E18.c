typedef struct Link {
    struct Link *next;
    char pad_04[0x10];
    struct Link *prev;
} Link;

typedef struct Node {
    char pad_00[0x74];
    Link link;
} Node;

static __inline__ unsigned char IsLinked(Link *link)
{
    return link->prev != 0;
}

static __inline__ void Unlink(Link *link)
{
    Link *prev = link->prev;

    if (prev != 0) {
        prev->next = link->next;
        if (link->next != 0)
            link->next->prev = link->prev;
        link->prev = 0;
    }
}

void func_115E18(char *object)
{
    Node *node = *(Node **)(object + 0x58);

    if (IsLinked(&node->link))
        Unlink(&node->link);
}
