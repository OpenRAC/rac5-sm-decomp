/* RAC5 role
 * Symbol: func_16A570
 * Name: ClaimNearestTargetObject
 * Kind: descriptive
 * Subsystem: Object behavior / Targeting
 * Confidence: medium
 * Behavior: Clears the current target and searches the level objects for the
 *   nearest active one with class key 0x47EC9871 that is switched on, at
 *   nearly the same height and within 4 units. When the claim byte of the
 *   owner is free or already holds the id of this object, it stores the
 *   target, computes a point 0.8 behind the target and steers towards it,
 *   refreshes the behavior state and writes its id into the claim byte.
 *   Otherwise it only refreshes the behavior state.
 * Evidence: func_01AB40 records the target position in a global, func_033F80
 *   receives the aim point and the own position, and func_16B2F0 gives the
 *   next state passed to func_1698B8. The class behind key 0x47EC9871 is not
 *   identified here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16A570; one complete USA placement
 */

/* LEVEL_02.REL:0x16A570 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int key;
} Class;

typedef struct {
    char pad00[8];
    unsigned char on;
    char pad09[7];
    Obj *owner;
    char pad14[8];
    Obj *target;
    unsigned char mover[0x38];
    unsigned char id;
    char pad59[0xB7];
    unsigned char claim;
} Ext;

struct Obj {
    char pad00[0x20];
    Vec3 dir;
    float pad2C;
    Vec3 pos;
    float pad3C;
    Class *cls;
    char pad44;
    unsigned char state;
    char pad46[0x0E];
    Ext *ext;
    char pad58[0x0C];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct {
    char pad00[0x44];
    Obj *objs;
    unsigned int count;
} World;

extern World *D_0021BD50;
extern void func_01AB40(Vec3 *p);
extern unsigned char func_033F80(unsigned char *o, float *v, int a2, int a3);
extern int func_16B2F0(Obj *o);
extern void func_1698B8(Obj *o, int state, int next);

static __inline__ int IsNear(float a, float b)
{
    if (!(__builtin_fabsf(a - b) <= 0.1f))
        return 0;
    return 1;
}

static __inline__ float DistSq(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ int CanClaim(Obj *owner, int id)
{
    int ok = 0;
    int claim = owner->ext->claim;

    if (claim == 0xFF || claim == id)
        ok = 1;
    return ok;
}

static __inline__ void AddScaled3(Vec4 *out, Vec3 *v, float k)
{
    out->x = out->x + v->x * k;
    out->y = out->y + v->y * k;
    out->z = out->z + v->z * k;
}

static __inline__ void Copy3(Vec4 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void func_16A570(Obj *o)
{
    Ext *e;
    Obj *best;
    Obj *c;
    float bestd;
    float d;
    unsigned int i;
    Obj *target;
    int next;
    Vec4 aim;

    e = o->ext;
    e->target = 0;
    best = 0;
    bestd = 16.0f;
    for (i = 0; i < D_0021BD50->count; i++) {
        c = &D_0021BD50->objs[i];
        if (c->cls != 0 && c->cls->key == 0x47EC9871u && (c->flags & 1) && c->ext->on != 0 &&
            (unsigned char)IsNear(o->pos.y, c->pos.y)) {
            d = DistSq(&o->pos, &c->pos);
            if (d < bestd) {
                bestd = d;
                best = c;
            }
        }
    }
    if (best != 0 && (unsigned char)CanClaim(e->owner, e->id)) {
        e->target = best;
        func_01AB40(&best->pos);
        target = e->target;
        Copy3(&aim, &target->pos);
        AddScaled3(&aim, &target->dir, -0.8f);
        func_033F80(e->mover, &aim.x, (int)&o->pos, 0);
        next = func_16B2F0(o);
        func_1698B8(o, o->state, next);
        e->owner->ext->claim = e->id;
    } else {
        next = func_16B2F0(o);
        func_1698B8(o, o->state, next);
    }
}
