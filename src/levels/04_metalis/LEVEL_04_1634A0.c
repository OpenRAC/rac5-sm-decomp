/* RAC5 role
 * Symbol: func_1634A0
 * Name: MoveBackToStart
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Frame step of the way back of an object. Computes which part of
 *   the path between goal and start is still ahead, moves a speed value toward
 *   one of two table values with a damped spring of at most two steps, and
 *   moves the object along the direction to the start, which also sets its
 *   three axes. When it is within 0.15 units or the remaining part is about
 *   zero, it puts the object on the start position, changes to state code 5
 *   and clears the record. Near the end it also starts animation 0 and waits
 *   until it is finished.
 * Evidence: The helpers and the records are those of LEVEL_02:0x161840, the
 *   movement to the goal, with start and goal exchanged. func_163E20 moves the
 *   object by a step, func_163DA0 clears the record, func_080188 starts an
 *   animation and func_07FF30 tests it. D_00231808 is used as the up vector.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1634A0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1634A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rate;
    float damp;
    float limit;
} Params;

typedef struct {
    float slow;
    float fast;
    Params spring;
} Table;

typedef struct {
    char pad00[0x18];
    Vec3 start;
    Vec3 goal;
    char pad30[0xC];
    float speed;
    float accel;
    char pad44[0x10];
    Vec3 place;
    char pad60[8];
    Table *tab;
} Ent;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 pos;
    char pad3C[9];
    unsigned char state;
    unsigned char step;
    char pad47[0x11];
    Ent *ent;
} Obj;

extern float D_0020841C;
extern const Vec3 D_00231808;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_163E20(Obj *o, Vec3 *v);
extern void func_163DA0(Ent *e);
extern void func_163018(Obj *o, unsigned char state, int flag);
extern void func_080188(Obj *o, unsigned int animation, float blend, int a, int b, float start);
extern int func_07FF30(Obj *o, int index);

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);

    if (!(square < 2.3841858e-7f)) {
        float k = 1.0f / sqrtf(square);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int MinV(int a, int b)
{
    return *Min(&a, &b);
}

static __inline__ unsigned char Near(float a, float b)
{
    if (!(fabsf(a - b) <= 0.009999999776482582f))
        return 0;
    return 1;
}

static __inline__ void Spring(const Params *p, float *pos, float *vel, float target)
{
    float rate = p->rate;
    float damp = p->damp;
    float limit = p->limit;
    int steps = MinV((int)(D_0020841C * 59.998802185058594f), 2);
    int i;

    for (i = 0; i < steps; i++) {
        *vel = (target - *pos) * rate - *vel * damp;
        if (*vel > limit)
            *vel = limit;
        else if (*vel < -limit)
            *vel = -limit;
        *pos += *vel;
    }
}

void func_1634A0(Obj *o)
{
    Ent *e = o->ent;
    Vec3 path;
    Vec3 left;
    Vec3 step;
    float len;
    float dist;
    float d;
    float k;
    float target;
    Table *tab;

    Sub(&path, &e->start, &e->goal);
    Sub(&left, &e->start, &e->place);
    len = Length(&path);
    dist = Length(&left);
    d = Dot(&left, &path);
    if (d > 0.0f)
        k = sqrtf(d) / len;
    else
        k = 0.0f;
    tab = e->tab;
    if (k < 0.2f)
        target = tab->slow;
    else
        target = tab->fast;
    Spring(&tab->spring, &e->speed, &e->accel, target);
    if (dist > 0.15000000596046448f && k > 0.0f && !Near(k, 0.0f)) {
        Scale(&o->forward, &left, 1.0f / dist);
        Cross(&o->right, &o->forward, &D_00231808);
        Normalize(&o->right);
        Cross(&o->up, &o->right, &o->forward);
        Scale(&step, &o->forward, e->speed);
        func_163E20(o, &step);
    } else {
        Copy(&o->pos, &e->start);
        func_163018(o, o->state, 5);
        func_163DA0(e);
        return;
    }
    if (o->step != 1) {
        if (k < 0.3f) {
            o->step = 1;
            func_080188(o, 0, 0.15f, 0, 1, 0.0f);
        }
    } else if (func_07FF30(o, 0)) {
        func_163018(o, o->state, 5);
        func_163DA0(e);
    }
}
