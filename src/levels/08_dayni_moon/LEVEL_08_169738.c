/* RAC5 role
 * Symbol: func_169738
 * Name: MoveTowardGoal
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves the object toward the goal point of its record. A progress
 *   value from the remaining and total path vectors selects one of two target
 *   speeds, and the current speed follows that target with a rate, a damping
 *   factor and a clamp from the record's table, in at most two steps scaled
 *   from the frame time D_00237E1C. While the goal is more than 0.15 away and
 *   the progress value is not yet near 1 it adds the step with func_169B60 and
 *   returns 0; otherwise it snaps to the goal, clears the motion with
 *   func_169AE0 and returns 1.
 * Evidence: func_169B60 adds the vector to the position at 0x30, and
 *   func_169AE0 clears the speed and acceleration fields at 0x3C and 0x40. The
 *   kind of object is not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x169738; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x169738 */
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
    char pad44[0x24];
    Table *tab;
} Ent;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    Ent *ent;
} Obj;

extern float D_00237E1C;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_169B60(Obj *o, Vec3 *v);
extern void func_169AE0(Ent *e);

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
    int steps = MinV((int)(D_00237E1C * 59.998802185058594f), 2);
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

int func_169738(Obj *o)
{
    Ent *e = o->ent;
    Vec3 left;
    Vec3 path;
    Vec3 step;
    float len;
    float dist;
    float d;
    float k;
    float target;
    Table *tab;

    Sub(&left, &e->goal, &o->pos);
    Sub(&path, &e->goal, &e->start);
    len = Length(&path);
    dist = Length(&left);
    d = Dot(&left, &path);
    if (d > 0.0f)
        k = 1.0f - sqrtf(d) / len;
    else
        k = 1.0f;
    tab = e->tab;
    if (k < 0.8f)
        target = tab->fast;
    else
        target = tab->slow;
    Spring(&tab->spring, &e->speed, &e->accel, target);
    if (dist > 0.15000000596046448f && k < 1.0f && !Near(k, 1.0f)) {
        Scale(&step, &left, e->speed / dist);
        func_169B60(o, &step);
        return 0;
    }
    Copy(&o->pos, &e->goal);
    func_169AE0(e);
    return 1;
}
