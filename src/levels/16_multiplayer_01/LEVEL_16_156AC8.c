/* RAC5 role
 * Symbol: func_156AC8
 * Name: FindPlayerInRange
 * Kind: descriptive
 * Subsystem: Object query / Player detection
 * Confidence: high
 * Behavior: Finds the first player whose object is inside the configured
 *   volume and within the configured ground-plane range. Stores that object as
 *   the target and returns 1, or returns 0 when there is none.
 * Evidence: func_112CE8 returns the first or second player. func_0763F8 is a
 *   point-in-volume test. The squared XZ distance is compared with the squared
 *   range.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x156AC8; one complete USA placement
 */

/* LEVEL_16.REL:0x156AC8 */
struct Vec3 {
    float x, y, z;
};
struct T {
    char pad[0x30];
    struct Vec3 pos;
};
struct Cand {
    char pad[0x59C];
    struct T *t;
};
struct Cfg {
    char pad[0x30];
    int f30;
    float range;
};
struct Aux {
    char pad[0x50];
    struct T *target;
};
struct Self {
    char pad[0x30];
    struct Vec3 pos;
    char pad3C[0x54 - 0x3C];
    struct Cfg *cfg;
    struct Aux *aux;
};
extern struct Cand *func_112CE8(int index);
extern int func_0763F8(int a, struct Vec3 *p);

static __inline__ float Dist2(struct Vec3 *d, struct Vec3 *a, struct Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
    return d->x * d->x + d->z * d->z;
}

int func_156AC8(struct Self *self)
{
    unsigned i;
    struct Cand *c;
    struct Cfg *cfg;
    struct Aux *aux;
    struct Vec3 q;
    struct Vec3 d;
    struct Vec3 *tp;

    cfg = self->cfg;
    aux = self->aux;
    for (i = 0; i < 2; i++) {
        c = func_112CE8(i);
        if (c != 0 && c->t != 0) {
            tp = &c->t->pos;
            q.x = c->t->pos.x;
            q.y = tp->y;
            q.z = tp->z;
            if (func_0763F8(cfg->f30, &q) != 0) {
                if (Dist2(&d, &q, &self->pos) <= cfg->range * cfg->range) {
                    aux->target = c->t;
                    return 1;
                }
            }
        }
    }
    return 0;
}
