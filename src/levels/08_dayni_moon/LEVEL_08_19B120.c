/* RAC5 role
 * Symbol: func_19B120
 * Name: ApplyPush
 * Kind: descriptive
 * Subsystem: Object movement / Planar velocity
 * Confidence: medium
 * Behavior: Applies a 2D push to the object's motion, except in states 4 and
 *   5. When the restart flag is set, the push becomes the new direction and
 *   speed, and the negated direction is stored as a second vector. Otherwise
 *   an object that is not in state 3 changes to state 0 or 1 according to the
 *   sign of its energy, unless the last argument is set. The part of the push
 *   along the facing vector is added to the energy, and the rest is added to
 *   the current velocity, which is split again into direction and speed.
 * Evidence: The accepted LEVEL_04:0x1D7B90 has the same argument list and
 *   the same velocity addition with a normalised result. It is called when an
 *   object is thrown. The names of the states and of the energy value are
 *   inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19B120; one complete USA placement
 */

/* LEVEL_08.REL:0x19B120 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float energy;
    char pad04[8];
    float speed;
    Vec2 dir;
    char pad18[0x48];
    int start;
    char pad64[4];
    int next;
    Vec2 lean;
    char pad74[8];
    char delay;
    char pad7D;
    unsigned char restart;
} Motion;

typedef struct {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[0x19];
    unsigned char state;
    char pad46[0x12];
    Motion *motion;
    char pad5C[0x14];
    float timer;
} Obj;

static __inline__ float Norm(Vec2 *d, Vec2 *s)
{
    float l;
    float one = 1.0f;
    float len;

    l = s->x * s->x + s->y * s->y;
    if (l < 2.3841858e-07f) {
        return 0.0f;
    }
    len = sqrtf(l);
    l = one / len;
    d->x = l * s->x;
    d->y = l * s->y;
    return len;
}

static __inline__ void Neg(Vec2 *d, Vec2 *s)
{
    d->x = -s->x;
    d->y = -s->y;
}

static __inline__ float Dot(Vec3 *a, Vec2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ void Along(Vec2 *d, Vec2 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->z * k;
}

static __inline__ void AddMul(Vec2 *d, Vec2 *a, Vec2 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
}

static __inline__ void Blend(Vec2 *dir, float *speed, Vec2 *v)
{
    AddMul(dir, v, dir, *speed);
    *speed = Norm(dir, dir);
}

void func_19B120(Obj *o, int a1, Vec2 *push, int a3, int keep)
{
    Motion *m = o->motion;
    Vec2 v;
    float d;

    if (o->state == 4 || o->state == 5) {
        return;
    }
    if (m->restart) {
        m->restart = 0;
        m->speed = Norm(&m->dir, push);
        Neg(&m->lean, &m->dir);
    } else {
        if (keep == 0 && o->state != 3) {
            if (m->energy < 0.0f) {
                o->state = 0;
                m->delay = 0x1E;
                m->next = m->start;
            } else {
                o->state = 1;
                o->timer = 15.0f;
            }
        }
        d = Dot(&o->dir, push);
        m->energy += d;
        Along(&v, push, &o->dir, -d);
        Blend(&m->dir, &m->speed, &v);
    }
}
