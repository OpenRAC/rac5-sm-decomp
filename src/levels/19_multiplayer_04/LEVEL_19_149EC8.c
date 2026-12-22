/* RAC5 role
 * Symbol: func_149EC8
 * Name: FollowOwnerOrientation
 * Kind: descriptive
 * Subsystem: Multiplayer / Orientation
 * Confidence: medium
 * Behavior: Reads two direction vectors from the parent object and copies
 *   the horizontal part of the first into the forward axis of this object. The
 *   vertical part follows the parent value with a damped spring step, or
 *   follows zero when the parent faces away. The forward axis is normalized,
 *   the side axis is rebuilt as a cross product with the stored axis, and it
 *   is normalized too.
 * Evidence: func_148208 copies two three-float vectors out of the parent
 *   record. D_001D4888 supplies the stiffness, damping and speed limit, and
 *   the step count comes from D_0019BEA4 times about 60. The kind of object is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x149EC8; one complete USA placement
 */

/* LEVEL_19.REL:0x149EC8 */
struct Rec_148208;

typedef struct St_149EC8 {
    char pad0[8];
    float v;
} St_149EC8;

typedef struct Obj_149EC8 {
    float a[3];
    char padC[4];
    float r[3];
    char pad1C[4];
    float q[3];
    char pad2C[0x54 - 0x2C];
    struct Rec_148208 **parent;
    St_149EC8 *st;
} Obj_149EC8;

extern struct {
    float k0;
    float k1;
    float lim;
} D_001D4888;
extern float D_0019BEA4;
extern float sqrtf(float x);
extern void func_148208(struct Rec_148208 *p, float *a, float *b);

static inline void follow(float *h, float *v, float target)
{
    int n = (int)(D_0019BEA4 * 59.99880218505859f);
    int two = 2;
    int *m = (two <= n) ? &two : &n;
    int i = *m;
    float k0 = D_001D4888.k0;
    float k1 = D_001D4888.k1;
    float lim = D_001D4888.lim;
    float f;

    if (i > 0)
    do {
        f = (target - *h) * k0 - *v * k1;
        *v = f;
        if (lim < f)
            *v = lim;
        else if (f < -lim)
            *v = -lim;
        *h += *v;
    } while (--i);
}

static inline void Normalize(float *v)
{
    float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (!(len2 < 2.3841858e-7f)) {
        inv = 1.0f / sqrtf(len2);
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
}

static inline void Cross(float *d, float *a, float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

static inline void SetXZ(float *d, float *a)
{
    d[0] = a[0];
    d[2] = a[2];
}

static inline float DotXZ(float *a, float *b)
{
    return a[0] * b[0] + a[2] * b[2];
}

void func_149EC8(Obj_149EC8 *o) {
    float A[3];
    float B[3];
    St_149EC8 *st = o->st;

    func_148208(*o->parent, A, B);
    SetXZ(o->q, A);
    if (DotXZ(o->q, B) > 0.0f)
        follow(&o->q[1], &st->v, A[1]);
    else
        follow(&o->q[1], &st->v, 0.0f);
    Normalize(o->q);
    Cross(o->r, o->q, o->a);
    Normalize(o->r);
}
