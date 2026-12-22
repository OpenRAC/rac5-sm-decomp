/* RAC5 role
 * Symbol: func_1EFA30
 * Name: FindNearbyTarget
 * Kind: descriptive
 * Subsystem: Actors / Target search
 * Confidence: high
 * Behavior: Collects up to 32 objects around the actor within the given
 *   radius and skips its owner's target, objects with flag 8, one fixed kind
 *   and objects without a handler. When visible is zero the first remaining
 *   object is returned. Otherwise each one is tested with a ray from 0.3 above
 *   the actor, and the unobstructed object closest in the horizontal plane is
 *   returned, or zero.
 * Evidence: func_01C150 fills the object list, func_10FA38 traces the
 *   segment and answers -1 when nothing is hit, and flag 8 of the actor's own
 *   grid node is set during the search and cleared afterwards. The kind
 *   0x9412C3E8 is still unnamed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1EFA30; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1EFA30 */
typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct Ray {
    V3 a;
    V3 b;
    V3 d;
} Ray;

typedef struct Info {
    char pad00[0x20];
    int f20;
    unsigned int id;
} Info;

typedef struct Sub {
    char pad00[0xC];
    unsigned short flags;
} Sub;

struct Obj;

typedef struct Owner {
    char pad00[0x59C];
    struct Obj *self;
} Owner;

typedef struct Cfg {
    Owner *owner;
    Sub sub;
} Cfg;

typedef struct Obj {
    char pad00[0x30];
    V3 pos;
    char pad3C[4];
    Info *info;
    char pad44[0x58 - 0x44];
    Cfg *cfg;
    char pad5C[8];
    unsigned int flags;
} Obj;

extern unsigned int func_01C150(Obj **out, int max, V3 *pos, int a, int b, int c, int d, float radius);
extern int func_10FA38(Ray *r, int *hit);

static __inline__ void Mark(Sub *s)
{
    s->flags |= 8;
}

static __inline__ void Unmark(Sub *s)
{
    s->flags &= ~8;
}

static __inline__ void Copy3(V3 *d, const V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(V3 *d, const V3 *a, const V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float DistXZ(const V3 *a, const V3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int Trace(Obj *self, Obj *o)
{
    Ray ray;
    int hit;

    Copy3(&ray.a, &self->pos);
    ray.a.y += 0.3f;
    Copy3(&ray.b, &o->pos);
    Sub3(&ray.d, &ray.b, &ray.a);
    return func_10FA38(&ray, &hit);
}

Obj *func_1EFA30(Obj *self, int visible, float radius)
{
    Obj *list[32];
    Obj *o;
    Obj *best;
    Cfg *cfg;
    float bestd;
    float d;
    unsigned int n;
    unsigned int i;

    cfg = self->cfg;
    bestd = 1e30f;
    best = 0;
    Mark(&cfg->sub);
    n = func_01C150(list, 0x20, &self->pos, 0x129, 0x101, 2, 1, radius);
    for (i = 0; i < n; i++) {
        o = list[i];
        if (o == self->cfg->owner->self) continue;
        if (o->flags & 8) continue;
        if (o->info->id == 0x9412C3E8) continue;
        if (o->info->f20 == 0) continue;
        if (!visible) return o;
        if (Trace(self, o) == -1) {
            d = DistXZ(&self->pos, &o->pos);
            if (best == 0 || d < bestd) {
                best = o;
                bestd = d;
            }
        }
    }
    Unmark(&cfg->sub);
    return best;
}
