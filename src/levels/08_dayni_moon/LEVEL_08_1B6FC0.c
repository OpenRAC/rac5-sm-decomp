/* RAC5 role
 * Symbol: func_1B6FC0
 * Name: UpdateRockFragment
 * Kind: descriptive
 * Subsystem: Level 08 / LunaRockShrapnel
 * Confidence: high
 * Behavior: Counts down the fragment's remaining life each frame. It
 *   releases the object when the life runs out or it falls 10 units below a
 *   floor height, and fades its alpha in proportion to the remaining life near
 *   the end. While the fragment is in state 0 it rotates it about its axis
 *   when the spin rate is large enough, applies gravity and velocity, tests
 *   for landing, normalises two axes and rebuilds the third by cross product.
 * Evidence: The class callback table names this body
 *   LunaRockShrapnel::update. func_135320 builds a matrix from an axis and an
 *   angle, func_136C80 combines it with the object, and func_1B7E10 is a
 *   landing test. The floor value D_0026F55C is read but not explained.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B6FC0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B6FC0 */
typedef struct {
    float vel[3];
    float decay;
    float axis[3];
    float spin;
} Motion;

typedef struct {
    float right[4];
    float up[4];
    float ahead[4];
    float pos[3];
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    char pad46[0x58 - 0x46];
    Motion *motion;
    char pad5C[8];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float life;
} Obj;

typedef struct {
    float w0;
    float fade_time;
    float gravity;
} Tuning;

extern float D_0026F55C;
extern const Tuning D_002704C8;
extern float fabsf(float);
extern float sqrtf(float);
extern void func_0845F8(Obj *o, int notify);
extern void func_135320(float *out, float *axis, float angle);
extern void func_136C80(Obj *out, Obj *in, float *m);
extern void func_1B7E10(Obj *o);

static __inline__ void SetAlpha(Obj *o, int alpha)
{
    o->flags |= 0x8000000;
    o->color = (alpha << 24) | 0xFFFFFF;
}

static __inline__ void SetAlphaF(Obj *o, float alpha)
{
    o->flags |= 0x8000000;
    o->color = ((int)alpha << 24) | 0xFFFFFF;
}

static __inline__ void Add3(float *d, float *a)
{
    d[0] += a[0];
    d[1] += a[1];
    d[2] += a[2];
}

static __inline__ void Scale3(float *d, float k)
{
    d[0] *= k;
    d[1] *= k;
    d[2] *= k;
}

static __inline__ void Normalize(float *d)
{
    float len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];

    if (!(len < 2.3841858e-07f))
        Scale3(d, 1.0f / sqrtf(len));
}

static __inline__ void Cross(float *d, float *a, float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

void func_1B6FC0(Obj *o)
{
    Motion *v = o->motion;
    float m[12];

    o->life -= v->decay;
    if (o->life <= 0.0f || o->pos[1] < D_0026F55C + -10.0f) {
        func_0845F8(o, 1);
        return;
    }
    if (o->life < D_002704C8.fade_time) {
        int alpha = (int)(o->life * 255.0f / D_002704C8.fade_time);

        o->flags |= 0x8000000;
        o->color = (alpha << 24) | 0xFFFFFF;
    }
    if (o->state == 0) {
        if (fabsf(v->spin) > 0.0001f) {
            func_135320(m, v->axis, v->spin);
            func_136C80(o, o, m);
        }
        v->vel[1] -= D_002704C8.gravity;
        Add3(o->pos, v->vel);
        func_1B7E10(o);
        Normalize(o->ahead);
        Normalize(o->up);
        Cross(o->right, o->up, o->ahead);
    }
}
