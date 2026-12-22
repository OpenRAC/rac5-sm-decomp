/* RAC5 role
 * Symbol: func_16F578
 * Name: UpdateChaseTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Targeting
 * Confidence: medium
 * Behavior: Counts down the actor's timer and keeps its target valid. A
 *   current target that is a homing beacon is kept while its state is 3;
 *   otherwise the nearest listed object in state 3 is chosen, or failing that
 *   the nearest player within 25 units whose position lies inside the allowed
 *   volume. With a target the actor switches to mode 5; without one it
 *   switches to mode 2 when the timer ends or the timeout test passes.
 * Evidence: The kind id compared with the target belongs to the HomingBeacon
 *   class in the callback table. func_111F10 returns the nearest player and
 *   its distance, func_076C28 is the volume test and func_16E838 sets the
 *   state. The class of the actor itself is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16F578; one complete USA placement
 */

/* LEVEL_17.REL:0x16F578 */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad0[0x24];
    unsigned id;
} Kind;
typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad1[4];
    Kind *kind;
    char pad1b;
    unsigned char state;
    char pad2[0x58 - 0x46];
    char **p58;
    char pad3[0x64 - 0x5C];
    unsigned flags;
    char pad4[0x80 - 0x68];
} Cand;
typedef struct Brain {
    char pad0[0x50];
    Cand *tgt;
    unsigned char f54;
} Brain;
typedef struct World {
    char pad0[0x2C];
    void *f2C;
    char *f30;
} World;
typedef struct {
    char pad0[0xC];
    Cand *list;
    char pad1[0x30 - 0x10];
    int n;
} Reg;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad1[0x45 - 0x3C];
    unsigned char state;
    char pad2[0x54 - 0x46];
    World *w;
    Brain *br;
    char pad3[0x70 - 0x5C];
    float f70;
    char pad4[0x59C - 0x74];
    Cand *c59C;
} Act;

extern Reg *D_001B1894;
extern char D_001C9FE8[];
extern int func_037C08(char *object);
extern int func_076C28(const void *volume, const float *point);
extern Act *func_111F10(float *pos, float *outDist);
extern void func_16E838(Act *a, int st, int m);
extern int func_143D58(char *a0, unsigned int a1, char *a2);

static __inline__ int IsPreferred(Cand *c)
{
    return c != 0 && c->kind->id == 0xC9B607EE;
}

static __inline__ float DistSqXZ(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ float DistSq(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Copy(Vec3 *o, Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static __inline__ Cand *NearestCandidate(Act *a)
{
    float best = 100.0f;
    Reg *r = D_001B1894;
    Cand *p = r->list;
    Cand *end = p + r->n;
    Cand *found = 0;

    for (; p != end; p++) {
        if ((p->flags & 1) && p->state == 3) {
            float d = DistSqXZ(&p->pos, &a->pos);

            if (d < best) {
                best = d;
                found = p;
            }
        }
    }
    return found;
}

static __inline__ unsigned char UpdateTarget(Brain *br, Act *a, World *w)
{
    float dist;
    Vec3 v;
    Cand *best;
    Act *near;

    if ((unsigned char)IsPreferred(br->tgt)) {
        if (br->tgt->state != 3)
            br->tgt = 0;
        if (br->tgt != 0)
            return 1;
    }
    best = NearestCandidate(a);
    if (best != 0) {
        br->tgt = best;
        return 1;
    }
    if (br->tgt != 0) {
        if (func_037C08(*br->tgt->p58) || !func_076C28(w->f2C, &br->tgt->pos.x) || DistSq(&a->pos, &br->tgt->pos) > 625.0f)
            br->tgt = 0;
        if (br->tgt != 0)
            return 1;
    }
    near = func_111F10(&a->pos.x, &dist);
    if (near != 0) {
        Copy(&v, &near->pos);
        if (func_076C28(w->f2C, &v.x) && dist <= 625.0f) {
            br->tgt = near->c59C;
            return 1;
        }
    }
    return 0;
}

void func_16F578(Act *a)
{
    Brain *br = a->br;
    World *w = a->w;

    a->f70 -= 1.0f;
    if (UpdateTarget(br, a, w))
        func_16E838(a, a->state, 5);
    else if (a->f70 <= 0.0f)
        func_16E838(a, a->state, 2);
    else if (func_143D58(w->f30, br->f54, D_001C9FE8))
        func_16E838(a, a->state, 2);
}
