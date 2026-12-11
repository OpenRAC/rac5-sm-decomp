/* LEVEL_23:0x01A970 -- copy of the LEVEL_01 source at 0x01BE60, with this module's local names. */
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
extern struct Grp D_001C42E0[];

struct Ent *func_01BE60(int g)
{
    struct Ent *best = 0;
    struct Ent *three = 0;
    struct Ent *one = 0;
    unsigned int i;

    for (i = 0; i < D_001C42E0[g].count; i++) {
        struct Ent *e = (struct Ent *)((i << 6) + (unsigned int)D_001C42E0[g].ents);

        if (e->used == 0) {
            if (e->kind == 2) {
                if (best == 0 || e->prio > best->prio)
                    best = e;
            } else if (e->kind == 3) {
                three = e;
            } else if (e->kind == 1) {
                one = (struct Ent *)((i << 6) + (unsigned int)D_001C42E0[g].ents);
            }
        }
    }
    if (best)
        return best;
    return one ? one : three;
}
