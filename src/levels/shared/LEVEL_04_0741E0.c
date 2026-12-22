/* RAC5 role
 * Symbol: func_0741E0
 * Name: InitBeamGeometry
 * Kind: descriptive
 * Subsystem: Effects / Beam geometry
 * Confidence: medium
 * Behavior: Clears two counters and stores the two end points and the axis.
 *   Computes the unit cross product of the axis and the segment as the side
 *   vector, a middle point halfway along the segment moved along the axis by
 *   the offset in the settings, and the vectors from the first point to the
 *   middle and from the middle to the second point. Stores a texture step
 *   equal to the texture scale divided by the segment count.
 * Evidence: The body calls only sqrtf; the horizontal length it computes is
 *   not used. The names beam and texture step come from the shape of the data
 *   and are not confirmed by a caller.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0741E0, LEVEL_08.REL + 0x077E48,
 *   LEVEL_24.REL + 0x06BC40; 3 complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x0741E0 */
extern float sqrtf(float x);

typedef struct Settings {
    char pad_00[0x1C];
    unsigned int segments;
    float offset;
    char pad_24[8];
    float texScale;
} Settings;

typedef struct Beam {
    float toMiddle[3];
    float *from;
    float fromMiddle[3];
    float *to;
    float *axis;
    float side[3];
    float middle[3];
    int w3C;
    int w40;
    float texStep;
    char pad_48;
    unsigned char b49;
    unsigned char b4A;
} Beam;

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Cross3(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ float LenSq3(float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __inline__ void Mul3(float *out, float *a, float k)
{
    out[0] = a[0] * k;
    out[1] = a[1] * k;
    out[2] = a[2] * k;
}

static __inline__ void Add3(float *v, float *a)
{
    v[0] = v[0] + a[0];
    v[1] = v[1] + a[1];
    v[2] = v[2] + a[2];
}

static __inline__ void AddMul3(float *v, float *a, float k)
{
    v[0] = v[0] + a[0] * k;
    v[1] = v[1] + a[1] * k;
    v[2] = v[2] + a[2] * k;
}

void func_0741E0(Beam *o, Settings *settings, float *from, float *to, float *axis)
{
    float d[3];
    float lenSq;
    float inv;

    o->w3C = 0;
    o->w40 = 0;
    o->from = from;
    o->to = to;
    o->axis = axis;
    Sub3(d, to, from);
    Cross3(o->side, axis, d);
    lenSq = LenSq3(o->side);
    if (!(lenSq < 2.3841858e-07f)) {
        inv = 1.0f / sqrtf(lenSq);
        Mul3(o->side, o->side, inv);
    }
    sqrtf(d[0] * d[0] + d[2] * d[2]);
    Mul3(o->middle, d, 0.5f);
    Add3(o->middle, from);
    AddMul3(o->middle, o->axis, settings->offset);
    Sub3(o->toMiddle, o->middle, from);
    Sub3(o->fromMiddle, to, o->middle);
    o->b49 = 1;
    o->b4A = 0;
    o->texStep = settings->texScale * (1.0f / (float)settings->segments);
}
