/* LEVEL_01:0x01BE60 -- find a free entry in group g's table, preferring the
 * requested kind; the kind test recomputes the entry address from the index. */
struct Ent {
    unsigned char used;
    char pad[11];
    int kind;
    int prio;
    char pad2[0x2C];
};
struct Grp {
    struct Ent *ents;
    unsigned int count;
};
extern struct Grp D_001F0EE0[];

struct Ent *func_01BE60(int g)
{
    struct Ent *best = 0;
    struct Ent *three = 0;
    struct Ent *one = 0;
    unsigned int i;

    for (i = 0; i < D_001F0EE0[g].count; i++) {
        struct Ent *e = (struct Ent *)((i << 6) + (unsigned int)D_001F0EE0[g].ents);

        if (e->used == 0) {
            if (e->kind == 2) {
                if (best == 0 || e->prio > best->prio)
                    best = e;
            } else if (e->kind == 3) {
                three = e;
            } else if (e->kind == 1) {
                one = (struct Ent *)((i << 6) + (unsigned int)D_001F0EE0[g].ents);
            }
        }
    }
    if (best)
        return best;
    return one ? one : three;
}
