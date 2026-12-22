/* RAC5 role
 * Symbol: func_164968
 * Name: PlayerTurretShot_Update
 * Kind: descriptive
 * Subsystem: Weapons / Turret shot
 * Confidence: high
 * Behavior: Adds the time step to the shot's age. While the age is below the
 *   life in the state, it moves the position along the direction by 40 units
 *   per second and gives the old and new positions with the distance to
 *   func_165248. When the life is over it builds a frame at the position that
 *   looks against the flight direction and passes it to func_165128.
 * Evidence: The function is the update slot of the class PlayerTurretShot.
 *   The other two axes of the frame come from two cross products starting from
 *   the constant vector at D_001CCD48. That func_165128 creates the end effect
 *   and func_165248 tests the segment for hits is inferred from their
 *   arguments.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x164968; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x164968 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Mat {
    Vec4 right;
    Vec4 up;
    Vec4 at;
    Vec4 pos;
} Mat;

typedef struct State {
    char pad00[0xC];
    float life;
} State;

typedef struct Obj {
    Vec4 dir;
    char pad10[0x20];
    Vec4 pos;
    char pad40[0x18];
    State *state;
    char pad5C[0x14];
    float age;
} Obj;

extern Vec4 D_001CCD48;

extern float sqrtf(float x);
extern void func_165128(Obj *o, Mat *frame);
extern void func_165248(Obj *o, Vec4 *from, Vec4 *to, float dist);

static __inline__ void Copy(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Neg(Vec4 *d, Vec4 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void AddScaled(Vec4 *d, Vec4 *a, Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Normalize(Vec4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(Vec4 *d, Vec4 *a, Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Orient(Mat *m)
{
    Cross(&m->right, &D_001CCD48, &m->at);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->at, &m->right);
    m->up.w = 0.0f;
}

void func_164968(Obj *o, float step)
{
    union {
        Mat frame;
        Vec4 path[2];
    } u;
    float dist;

    o->age = o->age + step;
    if (o->age >= o->state->life) {
        Copy(&u.frame.pos, &o->pos);
        Neg(&u.frame.at, &o->dir);
        Normalize(&u.frame.at);
        Orient(&u.frame);
        func_165128(o, &u.frame);
    } else {
        dist = step * 40.0f;
        Copy(&u.path[0], &o->pos);
        AddScaled(&o->pos, &o->pos, &o->dir, dist);
        Copy(&u.path[1], &o->pos);
        func_165248(o, &u.path[0], &u.path[1], dist);
    }
}
