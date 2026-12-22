/* RAC5 role
 * Symbol: func_1D57E0
 * Name: SteerAroundColliders
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Writes the target position, flattened to x and z, as the goal
 *   and then tests the way from the object to that goal against the colliders
 *   listed in the navigation block. For the nearest collider hit it takes the
 *   side that was struck, builds its normal and widened half sizes and lets
 *   func_015908 move the goal around that box, up to three times. It returns 1
 *   when nothing was in the way or the goal is reached, and 0 when the goal
 *   had to be moved.
 * Evidence: func_127A78 is the swept box test that returns the side number
 *   and the distance, func_1D7428 gives the radius of the object, and a
 *   collider with flag 2 in its link is skipped. What func_015908 computes is
 *   inferred from its arguments: goal, start, box center, normal and widened
 *   half sizes.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D57E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D57E0 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    Vec3 right;
    float w0C;
    Vec3 up;
    float w1C;
    Vec3 forward;
    float w2C;
    Vec3 pos;
    float w3C;
} Matrix;

typedef struct Collider Collider;

typedef struct {
    char pad00[0xC];
    void (*getMatrix)(Collider *c, Matrix *out);
    Vec2 extent;
} Info;

typedef struct {
    Info *info;
    unsigned int flags;
} Link;

struct Collider {
    Matrix m;
    char pad40[0x18];
    Link *link;
};

typedef struct {
    char pad00[0x47];
    unsigned char count;
} State;

typedef struct {
    char pad00[0x54];
    Collider **colliders;
    State *state;
} Obj;

extern float func_1D7428(Matrix *at);
extern int func_127A78(float *dist, Vec2 *from, Vec2 *dir, Vec2 *extent, Matrix *m, float radius, float len);
extern void func_015908(Vec2 *out, Vec2 *from, Vec2 *to, Vec2 *center, Vec2 *normal, Vec2 *side, float a, float b);

static __inline__ float SetLength(Vec2 *v, float size)
{
    float scale;
    float len;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 2.3841858e-07f) {
        return 0.0f;
    }
    len = sqrtf(scale);
    scale = size / len;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return len;
}

static __inline__ int IsSmall(float x, float limit)
{
    return __builtin_fabsf(x) <= limit;
}

static __inline__ void Flatten(Vec2 *out, Vec3 *a)
{
    out->x = a->x;
    out->z = a->z;
}

static __inline__ void FlattenNegated(Vec2 *out, Vec3 *a)
{
    out->x = -a->x;
    out->z = -a->z;
}

static __inline__ void Sub2(Vec2 *out, Vec2 *a, Vec2 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

int func_1D57E0(Obj *o, Matrix *at, Vec2 *goal, Vec3 *target)
{
    State *st;
    Collider **colliders;
    Vec2 from;
    Vec2 dir;
    Vec2 extent;
    float radius;
    float len;
    float best;
    int clear;
    unsigned int tries;
    int kind;
    unsigned int i;
    Collider *hit;

    colliders = o->colliders;
    st = o->state;
    Flatten(goal, target);
    if (st->count == 0) {
        return 1;
    }
    radius = func_1D7428(at);
    Flatten(&from, &at->pos);
    clear = 1;
    tries = 0;
    do {
        Sub2(&dir, goal, &from);
        len = SetLength(&dir, 1.0f);
        if ((unsigned char)IsSmall(len, 1e-05f)) {
            return 1;
        }
        kind = 0;
        best = 1e+30f;
        hit = 0;
        for (i = 0; i < st->count; i++) {
            Collider *c = colliders[i];
            Link *link = c->link;

            if ((link->flags & 2) == 0) {
                Matrix m;
                Matrix *mp;
                float dist;
                int k;

                mp = &c->m;
                if (link->info->getMatrix != 0) {
                    mp = &m;
                    link->info->getMatrix(c, mp);
                }
                k = func_127A78(&dist, &from, &dir, &link->info->extent, mp, radius, len);
                if (k != 0 && dist < best) {
                    kind = k;
                    best = dist;
                    hit = c;
                    extent = link->info->extent;
                }
            }
        }
        if (hit == 0) {
            break;
        }
        {
            Vec2 side;
            Vec2 normal;
            Vec2 center;
            float a;
            float b;
            float margin;

            clear = 0;
            margin = radius + 0.1f;
            if (kind == 1 || kind == 2) {
                Flatten(&side, &hit->m.forward);
                b = extent.z + margin;
                a = extent.x + margin;
                if (kind == 1) {
                    FlattenNegated(&normal, &hit->m.right);
                } else {
                    Flatten(&normal, &hit->m.right);
                }
            } else {
                Flatten(&side, &hit->m.right);
                b = extent.x + margin;
                a = extent.z + margin;
                if (kind == 3) {
                    FlattenNegated(&normal, &hit->m.forward);
                } else {
                    Flatten(&normal, &hit->m.forward);
                }
            }
            Flatten(&center, &hit->m.pos);
            func_015908(goal, &from, goal, &center, &normal, &side, a, b);
        }
        tries++;
    } while (tries < 3);
    return clear;
}
