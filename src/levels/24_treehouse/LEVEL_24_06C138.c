/* LEVEL_24:0x06C138 -- placement copy of LEVEL_04_0746D8.c: walks an owner's chain of nodes and their item lists up to the given counts, releasing every held resource, then empties the owner. */

struct Item_0746D8 {
    char pad[0x3C];
    struct Item_0746D8 *next;
};

struct Node_0746D8;

struct Link_0746D8 {
    int pad0;
    void *res;
    char pad1[8];
    struct Item_0746D8 *items;
    int pad2;
    struct Node_0746D8 *next;
};

struct Node_0746D8 {
    char pad[0x30];
    struct Link_0746D8 link;
};

struct Owner_0746D8 {
    char pad[0x3C];
    struct Node_0746D8 *head;
    void *tail;
};

struct Limits_0746D8 {
    char pad0[0x1C];
    unsigned int nodes;
    char pad1[0x38 - 0x20];
    unsigned int items;
};

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001C7018;
extern void func_090798(void *a0);

static __inline__ void Release(void *p)
{
    if (p != 0) {
        if (p == D_001C7018.record) {
            D_001C7018.record = 0;
        } else {
            func_090798(p);
        }
    }
}

void func_06C138(struct Owner_0746D8 *owner, struct Limits_0746D8 *lim)
{
    struct Node_0746D8 *head;
    struct Node_0746D8 *node;
    struct Node_0746D8 *next;
    struct Link_0746D8 *link;
    struct Item_0746D8 *item;
    struct Item_0746D8 *nextItem;
    unsigned int i;
    unsigned int j;

    head = owner->head;
    if (head != 0) {
        node = head;
        for (i = 0; i < lim->nodes; i++) {
            if (node != 0) {
                link = &node->link;
                next = link->next;
                if (link->res != 0) {
                    Release(link->res);
                    link->res = 0;
                }
                item = link->items;
                for (j = 0; j < lim->items && item != 0; j++) {
                    nextItem = item->next;
                    Release(item);
                    item = nextItem;
                }
                Release(node);
                node = next;
            }
        }
        owner->head = 0;
        owner->tail = 0;
    }
}
