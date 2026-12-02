/* LEVEL_05:0x13FA98 -- placement copy of LEVEL_01_1440A8.c: tears down the object's data block: runs the record cleanup, unlinks the block from its doubly linked list and, when the flag byte is set, releases the first N of its resource slots (clearing the global handle when it is the shared one). */
typedef struct Link {
    struct Link *next;
    char pad_04[0x10];
    struct Link *prev;
} Link;

typedef struct Data {
    char pad_00[4];
    Link link;
    char pad_1C[0x5C - 0x1C];
    int *slots[12];
    char pad_8C;
    unsigned char flag;
} Data;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001E5718;
extern const unsigned int D_0020B494;
extern void func_141968(char *record);
extern void func_094EA0(int *address);

static __inline__ void Unlink(Link *l)
{
    if (l->prev != 0) {
        l->prev->next = l->next;
        if (l->next != 0) {
            l->next->prev = l->prev;
        }
        l->prev = 0;
    }
}

static __inline__ void Release(int **slot)
{
    if (*slot != 0) {
        if (*slot == D_001E5718.record) {
            D_001E5718.record = 0;
        } else {
            func_094EA0(*slot);
        }
        *slot = 0;
    }
}

void func_13FA98(char *obj)
{
    Data *d;
    unsigned int i;

    d = *(Data **)(obj + 0x58);
    func_141968(obj);
    Unlink(&d->link);
    if (d->flag != 0) {
        for (i = 0; i < D_0020B494; i++) {
            Release(&d->slots[i]);
        }
    }
}
