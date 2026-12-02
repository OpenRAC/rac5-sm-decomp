/* LEVEL_15:0x07B860 -- placement copy of LEVEL_01_0978C8.c: walks the active node table and fires each node's callback on its list entries. */
struct Particle;

typedef struct PAR_Group {
    struct PAR_Group *previous;
    struct PAR_Group *next;
    union {
        struct {
            struct PAR_Group *outer_next;
            struct PAR_Group *outer_previous;
        } head;
        struct {
            struct Particle *records;
            unsigned short first;
            unsigned short count;
        } batch;
    } links;
} PAR_Group;
struct Node {
    unsigned int w;
    int pad4[2];
    void (*fn)(struct PAR_Group *l);
    struct PAR_Group head;
    char pad20[8];
};
extern char D_001B030C[];
extern char D_0014B0E4;
extern void func_07AC80(struct Node *n, struct PAR_Group *l);

void func_07B860(int lo, int hi)
{
    unsigned short *p;
    unsigned short *end;
    char *g = D_001B030C;
    D_0014B0E4 = 1;
    p = (unsigned short *)(g + 0x2A04);
    end = p + *(int *)(g + 0x2C04);
    for (; p != end; p++) {
        struct Node *n = (struct Node *)(g + *p * 0x28);
        struct PAR_Group *l = &n->head;
        int type;
        int c1;
        int c2;
        if (l->next == l && l->links.head.outer_previous == l) {
            continue;
        }
        type = n->w >> 27;
        c1 = type < lo;
        c2 = hi < type;
        if (c2 | c1) {
            continue;
        }
        {
            void (*fn)(struct PAR_Group *) = n->fn;
            struct PAR_Group *stop = l;
            do {
                struct PAR_Group *next = l->links.head.outer_previous;
                if (l->next != l) {
                    fn(l);
                    func_07AC80(n, l);
                }
                l = next;
            } while (l != stop);
        }
    }
}
