/* LEVEL_17:0x1713C0 -- placement copy of LEVEL_16_17B908.c: gathers nearby objects and drops those of two kinds from the list. */
struct Kind {
    char pad[0x24];
    unsigned id;
};
struct Link {
    int *first;
};
struct Item {
    char pad[0x40];
    struct Kind *kind;
    char pad44[0x14];
    int **link;
};
struct Owner {
    char pad[0x30];
    char pos[1];
};
extern int func_01A3D8(struct Item **buf, int max, char *pos, int a, int b, int c, int d);
extern int func_037C18(const void *actor, const void *other);

int func_1713C0(struct Owner *owner)
{
    struct Item *buf[32];
    unsigned n;
    unsigned i;
    n = func_01A3D8(buf, 0x20, owner->pos, 0x129, 0x101, 6, 1);
    for (i = 0; i < n; i++) {
        if (buf[i]->kind->id == 0xC7358C6B) {
            if (func_037C18(*buf[i]->link, owner) == 0)
                goto remove;
        }
        if (buf[i]->kind->id == 0x9A64B044) {
remove:
            buf[i] = buf[--n];
            i--;
        }
    }
    return n;
}
