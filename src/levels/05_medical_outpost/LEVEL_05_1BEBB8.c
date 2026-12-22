/* RAC5 role
 * Symbol: func_1BEBB8
 * Name: UpdateTumblingPiece
 * Kind: descriptive
 * Subsystem: Effects / Physics debris
 * Confidence: high
 * Behavior: Counts the timer of a moving piece down and removes it,
 *   returning 0, when the time is over or it has fallen below -120. In the
 *   last part of its life it fades the color alpha out. While it has not
 *   landed it rotates the piece about its spin axis, applies gravity to the
 *   velocity and moves it. Every third step it also tests the new position
 *   against the world and rebuilds three orthogonal axes of the given scale.
 *   It returns 1 while the piece is alive.
 * Evidence: func_11FD58 builds a rotation from an axis and an angle,
 *   func_121498 multiplies it into the object matrix, func_1BF400 tests the
 *   world and sets the byte at 0x45, and func_079CF8 removes the object. The
 *   class of the piece is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1BEBB8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1BEBB8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[5];
    unsigned char landed;
    char pad46[0x1E];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
} Obj;

typedef struct {
    Vec3 vel;
    float step;
    Vec3 axis;
    float spin;
    signed char wait;
} Motion;

typedef struct {
    float pad00;
    float fade;
    float gravity;
} Config;

extern float sqrtf(float x);
extern void func_079CF8(Obj *o, int notify);
extern void func_11FD58(void *out, float *axis, float angle);
extern void func_121498(float *o, float *a, float *b);
extern void func_1BF400(Obj *obj, int p, float *q);

static __inline__ void Add3(Vec4 *out, Vec3 *v)
{
    out->x = out->x + v->x;
    out->y = out->y + v->y;
    out->z = out->z + v->z;
}

static __inline__ void Scale3(Vec4 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Normalize3(Vec4 *v)
{
    float n2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(n2 < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(n2);
        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}

static __inline__ void Cross3(Vec4 *out, Vec4 *a, Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int func_1BEBB8(Obj *o, Motion *p, Config *c, float scale)
{
    float turn[12];
    float t;

    t = o->timer - p->step;
    o->timer = t;
    if (t <= 0.0f || o->pos.y < -120.0f) {
        func_079CF8(o, 1);
        return 0;
    }
    if (t < c->fade) {
        o->flags |= 0x08000000;
        o->color = ((int)(t * 255.0f / c->fade) << 24) | 0xFFFFFF;
    }
    if (o->landed == 0) {
        if (__builtin_fabsf(p->spin) > 9.99999974737875e-05f) {
            func_11FD58(turn, &p->axis.x, p->spin);
            func_121498(&o->right.x, &o->right.x, turn);
        }
        p->vel.y = p->vel.y - c->gravity;
        Add3(&o->pos, &p->vel);
        if (p->wait <= 0) {
            func_1BF400(o, (int)p, (float *)c);
            p->wait = 2;
            Normalize3(&o->forward);
            Normalize3(&o->up);
            Cross3(&o->right, &o->up, &o->forward);
            if (scale != 1.0f) {
                Scale3(&o->forward, scale);
                Scale3(&o->up, scale);
                Scale3(&o->right, scale);
            }
        }
        p->wait--;
    }
    return 1;
}
