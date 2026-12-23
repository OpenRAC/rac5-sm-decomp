/* RAC5 role
 * Symbol: func_1556C0
 * Name: UpdateChargeAtTarget
 * Kind: inferred
 * Subsystem: Moby / Charge state
 * Confidence: medium
 * Behavior: Per-frame step of a state in which the object runs at its
 *   target. It leaves the state when the target left the trigger volume, when
 *   the state time has run out, when the contact test succeeds, when the
 *   target is behind the object, or when another group member of the same type
 *   in state 15 is within 2.5 units ahead; otherwise it passes the target
 *   position to the mover and moves the attached collision proxy.
 * Evidence: func_076698 is the volume test, func_1548F0 is the decision step
 *   whose result goes to func_154A90, and func_0868F0 and func_086308 remove
 *   and register the proxy in D_001DE578 as in the sibling update of this
 *   class. func_1555C8 compares distances and calls the target; the class and
 *   the names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1556C0; one complete USA placement
 */

/* LEVEL_19.REL:0x1556C0 */
struct TriggerVolume;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x34 - 0x18];
} Rec34;

typedef struct {
    char pad00[4];
    Rec34 *recs;
    char pad08[0x3F - 8];
    unsigned char b3F;
} Type;

typedef struct Obj Obj;

typedef struct {
    unsigned short id;
    unsigned char pad2;
    unsigned char b3;
    Obj *target;
    Vec3 lo;
    Vec3 hi;
    unsigned char b20;
    char pad21;
    unsigned short u22;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad24[0x40 - 0x24];
    Obj *aim;
} State;

typedef struct {
    Obj *obj;
    char pad04[0x18];
} Member;

typedef struct {
    char pad00[0x58];
    Member *members;
} Group;

typedef struct {
    float x;
    float z;
    char pad08[0x28];
    Group *group;
    char pad34;
    unsigned char b35;
    char pad36[2];
    const struct TriggerVolume *area;
} Mover;

struct Obj {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    unsigned char b45;
    char pad46[0x54 - 0x46];
    Mover *mover;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float time;
};

typedef struct {
    char pad[0x68];
} Rec68;

extern float D_001C3A20;
extern char D_001D59C0[];
extern char D_001BEF68[];
extern Rec68 D_001DE578[];

extern float sqrtf(float x);
extern int func_076698(const struct TriggerVolume *volume, const float *point);
extern int func_1548F0(Obj *o);
extern void func_154A90(Obj *o, int b, int r);
extern int func_02DC20(float amount, Mover *m, Obj *o, char *table, int n);
extern int func_02E2F8(Mover *m, Obj *o, char *table, Vec3 *dir, int n);
extern void func_0868F0(Rec68 *r, unsigned int index);
extern void func_086308(Rec68 *r, Proxy *p, Vec3 *lo, Vec3 *hi, unsigned int bits);
extern int func_1555C8(Obj *o);

static __inline__ void Add3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ float SetLength2(float *d, float length)
{
    float scale = d[0] * d[0] + d[1] * d[1];
    float len;
    float result;

    if (scale < 2.384185791015625e-07f)
        result = 0.0f;
    else {
        len = sqrtf(scale);
        scale = length / len;
        d[0] = scale * d[0];
        d[1] = scale * d[1];
        result = len;
    }
    return result;
}

static __inline__ void ToTarget(float *d, const Obj *t, const Vec3 *from)
{
    d[0] = t->pos.x - from->x;
    d[1] = t->pos.z - from->z;
}

static __inline__ float Dot2(const float *d, const Vec3 *v)
{
    return d[0] * v->x + d[1] * v->z;
}

static __inline__ Member *GetMember(Group *g, int i)
{
    return &g->members[i];
}

static __inline__ void SetGoal(Mover *m, const Vec3 *p)
{
    m->x = p->x;
    m->z = p->z;
}

static __inline__ unsigned char LostTarget(Obj *o, State *st)
{
    if (o->mover->area != 0) {
        if (func_076698(o->mover->area, &st->aim->pos.x) == 0) {
            st->aim = 0;
            return 1;
        }
    }
    return 0;
}

static __inline__ unsigned int GetFlags(Obj *t)
{
    Type *type = t->type;
    Rec34 *rec = &type->recs[t->b44];
    unsigned int base = t->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int f = base | 0x81;

    if (rec->w0C == 0)
        f = alt;
    if (rec->w10 != 0)
        f |= 0x100;
    if (rec->w14 != 0)
        f |= 0x200;
    if (type->b3F == 1)
        f |= 0x800;
    if ((t->flags >> 3) & 1)
        f |= 0x400;
    return f;
}

static __inline__ void Remove(Rec68 *r, Proxy *p)
{
    if (p->id != 0xFFFF) {
        func_0868F0(r, p->id);
        p->id = 0xFFFF;
    }
}

static __inline__ void SetState(Obj *o, int state)
{
    func_154A90(o, o->b45, state);
}

static __inline__ void Register(Proxy *p, int group, Vec3 *lo, Vec3 *hi, unsigned int fl)
{
    Remove(&D_001DE578[p->b3], p);
    p->b3 = group;
    func_086308(&D_001DE578[group], p, lo, hi, fl);
}

static __inline__ void UpdateProxy(Proxy *p)
{
    Obj *t = p->target;
    Vec3 lo;
    Vec3 hi;

    Add3(&lo, &p->lo, &t->pos);
    Add3(&hi, &p->hi, &t->pos);
    Register(p, p->b20, &lo, &hi, GetFlags(t) | p->u22);
}

void func_1556C0(Obj *obj)
{
    Mover *m = obj->mover;
    State *st = obj->state;
    Group *g;
    Obj *e;
    unsigned int i;
    int next;

    if (LostTarget(obj, st)) {
        SetState(obj, 3);
        return;
    }
    if (obj->time <= 0.0f) {
        next = func_1548F0(obj);
        SetState(obj, next);
        return;
    }
    SetGoal(m, &st->aim->pos);
    if (m->b35)
        func_02DC20(D_001C3A20, m, obj, D_001D59C0, 0);
    else
        func_02E2F8(m, obj, D_001BEF68, &obj->dir, 0);
    UpdateProxy(&st->proxy);
    if (func_1555C8(obj)) {
        SetState(obj, 11);
        return;
    }
    {
        float d[2];
        float len;

        ToTarget(d, st->aim, &obj->pos);
        len = SetLength2(d, 1.0f); /* FAKEMATCH: the length is set again before it is read; the assignment only decides which values stay in registers; without it the code is 8 bytes longer */
        if (Dot2(d, &obj->dir) <= 0.0f)
            SetState(obj, 10);
        g = m->group;
        if (g != 0) {
            Type *type = obj->type;

            for (i = 0; i < 12; i++) {
                float d2[2];

                e = GetMember(g, i)->obj;
                if (e == 0)
                    continue;
                if (e->type != type)
                    continue;
                if (e->b45 != 15)
                    continue;
                ToTarget(d2, e, &obj->pos);
                len = SetLength2(d2, 1.0f);
                if (len < 2.5f) {
                    if (Dot2(d2, &obj->dir) >= 0.7f) {
                        SetState(obj, 10);
                        return;
                    }
                }
            }
        }
    }
}
