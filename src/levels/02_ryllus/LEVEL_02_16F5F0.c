/* RAC5 role
 * Symbol: func_16F5F0
 * Name: StepBouncingFragment
 * Kind: inferred
 * Subsystem: Level 02 / Debris
 * Confidence: medium
 * Behavior: Moves an object by its velocity over one 30 Hz step, applies
 *   gravity and tracks its height above the landing level. When the height
 *   goes below zero it puts the object back, reverses the vertical speed at 65
 *   percent, damps the horizontal speeds, enforces a minimum bounce speed of
 *   2, and picks a new random unit axis and spin rate. It then builds a
 *   rotation from the axis and rate and applies it to the object.
 * Evidence: The time step is 1/30 and the gravity step is -0.32666668. The
 *   axis comes from one uniform height and one uniform angle, a standard
 *   unit-sphere pick. func_12A0F0 forwards the axis and rate, and func_12B268
 *   combines the result with the object.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16F5F0; one complete USA placement
 */

/* LEVEL_02.REL:0x16F5F0 */
typedef struct {
    float vel[3];
    float height;
    float axis[3];
    float rate;
} Part;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Part *part;
} Obj;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_12A0F0(float *out, float *axis, float angle);
extern void func_12B268(Obj *o, float *m, Obj *src);

static __inline__ void Scale3(float *d, float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
}

static __inline__ void Add3(float *d, float *s)
{
    d[0] += s[0];
    d[1] += s[1];
    d[2] += s[2];
}

static __inline__ float SinFromCos(float c, float angle)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ float RandomRange(float base, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + base;
}

static __inline__ void RandomAxis(float *d)
{
    float angle, c, s, r;

    d[2] = (float)rand() * 9.3132257e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(c, angle);
    r = sqrtf(1.0f - d[2] * d[2]);
    d[0] = c * r;
    d[1] = s * r;
}

void func_16F5F0(Obj *o)
{
    Part *p = o->part;
    float v[3];
    float m[16];

    Scale3(v, p->vel, 0.033333335f);
    p->vel[1] += -0.32666668f;
    Add3(o->pos, v);
    p->height += v[1];
    if (p->height < 0.0f) {
        o->pos[1] -= p->height;
        p->height = 0.0f;
        p->vel[1] *= -0.65f;
        p->vel[2] *= 0.65f;
        p->vel[0] *= 0.65f;
        if (p->vel[1] > -2.0f)
            p->vel[1] = 2.0f;
        RandomAxis(p->axis);
        p->rate = RandomRange(0.04f, 0.050000011920928955f);
    }
    func_12A0F0(m, p->axis, p->rate);
    func_12B268(o, m, o);
}
