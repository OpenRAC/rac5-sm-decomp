/* RAC5 role
 * Symbol: func_15D6F0
 * Name: UpdateCrabObjectDebris
 * Kind: descriptive
 * Subsystem: Destructible objects / Debris
 * Confidence: high
 * Behavior: Walks the eight-slot debris record. Each piece with flag 2 is
 *   turned by a fixed angle around its own axis. A moving piece is swept as a
 *   sphere of radius 0.2 against the world: on the first hit it bounces, with
 *   its velocity halved and its vertical speed reversed, on the second hit it
 *   gets a random level to settle at, and without a hit it is dropped once it
 *   is 20 units below the object. A settling piece is dropped when its
 *   vertical axis component crosses that level.
 * Evidence: The class callback table names this body
 *   CrabObjectController::update. func_124090 builds a rotation, func_1259F0
 *   multiplies matrices and func_013F00 moves an actor with collision. The
 *   meaning of the float at 0x24 of a piece as an axis component is inferred
 *   from the matrix layout.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x15EA10
 */

/* LEVEL_01.REL:0x15EA10 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Sphere {
    Vec3 pos;
    float radius;
} Sphere;

typedef struct Piece {
    char pad_00[0x24];
    float up;
    char pad_28[8];
    Vec3 pos;
} Piece;

typedef struct Debris {
    Piece *pieces[8];
    Vec4 vel[8];
    Vec4 axis[8];
    float stop[8];
    unsigned char flags[8];
    unsigned int count;
} Debris;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x18];
    Debris *debris;
} Obj;

extern void *memset(void *p, int c, unsigned int n);
extern int rand(void);
extern void func_124090(float *m, Vec4 *axis, float angle);
extern void func_1259F0(Piece *out, Piece *a, float *m);
extern int func_013F00(Sphere *sphere, Vec4 *vel, int a, int b, float step);

static __inline__ void Copy3(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float RandomRange(float low, float high)
{
    return (float)rand() * 4.6566129e-10f * (high - low) + low;
}

void func_15D6F0(Obj *o)
{
    float m[12];
    Sphere sphere;
    Debris *d;
    Piece *p;
    unsigned int i;
    unsigned int flags;
    float before;

    d = o->debris;
    for (i = 0; i < d->count; i++) {
        flags = d->flags[i];
        if (flags & 2) {
            p = d->pieces[i];
            before = p->up;
            func_124090(m, &d->axis[i], (0.418879062f * STEP));
            func_1259F0(p, p, m);
            if (flags & 8) {
                if ((d->stop[i] <= p->up && before < d->stop[i]) || (p->up <= d->stop[i] && d->stop[i] < before))
                    d->flags[i] = 0;
            } else {
                Sphere start;

                memset(&start, 0, sizeof(start));
                start.pos = p->pos;
                start.radius = 0.2f;
                sphere = start;
                if (func_013F00(&sphere, &d->vel[i], 0x38, 0, (0.026666671f * STEP * STEP)) != 0) {
                    Copy3(&p->pos, &sphere.pos);
                    if (!(flags & 4)) {
                        d->flags[i] |= 4;
                        d->vel[i].x *= 0.5f;
                        d->vel[i].y *= -0.4f;
                        d->vel[i].z *= 0.5f;
                    } else {
                        d->flags[i] |= 8;
                        d->stop[i] = RandomRange(-0.5f, 0.5f);
                    }
                } else {
                    Copy3(&p->pos, &sphere.pos);
                    if (20.0f < o->pos.y - p->pos.y)
                        d->flags[i] = 0;
                }
            }
        }
    }
}
