/* LEVEL_17:0x019E50 -- copy of the LEVEL_01 source at 0x01BE60, with this module's local names. */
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
extern struct Grp D_0018FF80[];

struct Ent *func_01BE60(int g)
{
    struct Ent *best = 0;
    struct Ent *three = 0;
    struct Ent *one = 0;
    unsigned int i;

    for (i = 0; i < D_0018FF80[g].count; i++) {
        struct Ent *e = (struct Ent *)((i << 6) + (unsigned int)D_0018FF80[g].ents);

        if (e->used == 0) {
            if (e->kind == 2) {
                if (best == 0 || e->prio > best->prio)
                    best = e;
            } else if (e->kind == 3) {
                three = e;
            } else if (e->kind == 1) {
                one = (struct Ent *)((i << 6) + (unsigned int)D_0018FF80[g].ents);
            }
        }
    }
    if (best)
        return best;
    return one ? one : three;
}
