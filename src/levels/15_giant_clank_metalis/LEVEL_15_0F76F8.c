/* RAC5 role
 * Symbol: func_0F76F8
 * Name: EmitTrailBySpeed
 * Kind: inferred
 * Subsystem: Effects / Trail emitter
 * Confidence: medium
 * Behavior: Builds an argument record with the difference and the sum of the
 *   points D_0016F348 and D_0016F358 and two table pointers. Multiplies the
 *   length of the vector D_002ECBB8 by a rate from the level state and adds it
 *   to the accumulator D_002ECBC4; for every whole unit reached it calls
 *   func_13CC58 once with the count, the first fraction and the step between
 *   units, and keeps the remainder.
 * Evidence: floorf splits the accumulator into a whole count passed to
 *   func_13CC58 and the remainder stored back in D_002ECBC4. What func_13CC58
 *   creates from the record is still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F76F8, LEVEL_21.REL + 0x0F76F8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F76F8 */
typedef struct { unsigned char pad0[0x2C]; int h; unsigned char rest[0x40000 - 0x30]; } Chunk0;
typedef struct { unsigned char pad[0x4070]; float f; unsigned char rest[0x40000 - 0x4074]; } Chunk1;
typedef union { Chunk0 a; Chunk1 b; } Chunk;
typedef struct {
    float diff[3];
    float sum[3];
    void *p;
    void *q;
} Args;

extern Chunk D_002A8B58[];
extern float D_002ECBB8[3];
extern float D_002ECBC4;
extern float D_0016F348[3];
extern float D_0016F358[3];
extern char D_002F3D98[];
extern char D_0015BA30[];
extern float sqrtf(float x);
extern float floorf(float x);
extern void func_13CC58(int h, Args *a, int n, float f, float g);

static __inline__ void Emit(int h, Args *a, float rate, float *timer)
{
    float inv;
    float frac;
    float t;
    float fl;

    inv = rate != 0.0f ? 1.0f / rate : 0.0f;
    frac = *timer;
    t = frac + rate;
    fl = floorf(t);
    if (fl > 0.0f) {
        func_13CC58(h, a, (int)fl, (1.0f - frac) * inv, inv);
        *timer = t - fl;
    } else {
        *timer = t;
    }
}

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_0F76F8(void)
{
    Args v;
    char *p = D_002F3D98;
    float len;
    float scale;
    int h;

    len = sqrtf(Dot3(D_002ECBB8, D_002ECBB8));
    h = D_002A8B58[0].a.h;
    scale = (D_002A8B58[1].b.f * 99.0f + 1.0f) * len * 5.0f;
    Sub3(v.diff, D_0016F348, D_0016F358);
    Add3(v.sum, D_0016F348, D_0016F358);
    v.p = p;
    v.q = D_0015BA30;
    Emit(h, &v, scale, &D_002ECBC4);
}
