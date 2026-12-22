/* RAC5 role
 * Symbol: func_1E48B8
 * Name: StartThrownPiece
 * Kind: inferred
 * Subsystem: Actor movement / Random values
 * Confidence: medium
 * Behavior: Prepares an actor and its work record for a throw along a given
 *   direction. The velocity is the direction times a random value from the
 *   first range of the table. The second axis is the unit cross product of the
 *   direction with the reference axis D_0022CE08, or with the actor's own axis
 *   when the direction is almost vertical. A second range gives one value, and
 *   a third gives the inverse of a time in thirtieths of a second. The last
 *   byte is the last argument, or a random 0 or 1 when that is -1. The actor's
 *   state byte is cleared, its timer is set to 1 and its byte at 0x77 to 0x20.
 * Evidence: The accepted callers pass the actor, its work record at 0x58, a
 *   constant table, a computed vector and -1. The random numbers are rand
 *   scaled by 2 to the power -31. How the values are used afterwards is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1E48B8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1E48B8 */
extern int rand(void);
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float lo;
    float hi;
} Range;

typedef struct {
    Range distance;
    Range size;
    Range time;
} Params;

typedef struct {
    Vec3 pos;
    float rate;
    Vec3 axis;
    float size;
    char spin;
} Particle;

typedef struct {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[0x19];
    unsigned char state;
    char pad46[0x2A];
    float timer;
    char pad74[3];
    unsigned char mode;
} Obj;

extern Vec3 D_0022CE08;

static __inline__ float Rnd(float lo, float hi)
{
    float d;

    d = hi - lo;
    return lo + d * ((float)rand() * 4.6566128730773926e-10f);
}

static __inline__ void Scale(Vec3 *d, Vec3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Norm(Vec3 *v)
{
    float l = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (l < 2.3841858e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(l);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return 1;
}

static __inline__ void UnitCross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    Cross(o, a, b);
    Norm(o);
}

void func_1E48B8(Obj *o, Particle *p, Params *r, Vec3 *dir, char spin)
{
    o->state = 0;
    o->timer = 1.0f;
    Scale(&p->pos, dir, Rnd(r->distance.lo, r->distance.hi));
    if (dir->y < 0.95f) {
        UnitCross(&p->axis, &D_0022CE08, dir);
    } else {
        UnitCross(&p->axis, &o->dir, dir);
    }
    p->size = Rnd(r->size.lo, r->size.hi);
    p->rate = 1.0f / (Rnd(r->time.lo, r->time.hi) * 30.0f);
    if (spin == -1) {
        p->spin = rand() % 2;
    } else {
        p->spin = spin;
    }
    o->mode = 0x20;
}
