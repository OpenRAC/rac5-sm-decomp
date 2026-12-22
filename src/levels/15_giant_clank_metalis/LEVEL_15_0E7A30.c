/* RAC5 role
 * Symbol: func_0E7A30
 * Name: FillRandomParticleSpawns
 * Kind: inferred
 * Subsystem: Particles / Random numbers
 * Confidence: medium
 * Behavior: Fills n output vectors from n range records with one chain of
 *   pseudo-random numbers started by rand. For each entry, x and y are a point
 *   at a random angle on a circle whose radius is drawn from the range z to w,
 *   and z and w are the cosine and sine of an angle drawn from the range x to
 *   y with a random sign.
 * Evidence: The step function is the 16807 generator with Schrage's 127773
 *   and 2836 split, computed in floats as in the accepted LEVEL_01:0x17ED78.
 *   The factors 2.9e-9 and 4.66e-10 map its result to -pi..pi and 0..1. The
 *   use of the vectors by the caller is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0E7A30, LEVEL_21.REL + 0x0E7A30; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0E7A30 */
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

typedef struct { float x, y, z, w; } Vec4;

static __inline__ float Step(float s)
{
    int q;

    q = (int)(s * 7.826379260222893e-06f);
    return fabsf((s - (float)q * 127773.0f) * 16807.0f - (float)q * 2836.0f);
}

static __inline__ float Sin(float a, float c)
{
    float s;

    s = sqrtf(1.0f - c * c);
    if (a < 0.0f) {
        s = -s;
    }
    return s;
}

void func_0E7A30(Vec4 *dst, Vec4 *src, int n)
{
    float seed;
    float s;
    float th;
    float ph;
    float u;
    float v;
    float ct;
    float st;
    float cp;
    float sp;
    float t;
    float du;
    float dv;
    float x;
    float y;
    float z;
    float w;
    int i;

    seed = (float)rand();
    for (i = 0; i < n; i++) {
        x = src[i].x;
        y = src[i].y;
        z = src[i].z;
        w = src[i].w;
        th = seed * 2.925836239953128e-09f + -3.1415927f;
        s = Step(seed);
        du = (y - x) * 4.656612873077393e-10f;
        u = x + du * s;
        dv = (w - z) * 4.656612873077393e-10f;
        s = Step(s);
        t = s * 4.656612873077393e-10f + 0.5f;
        s = Step(s);
        t = floorf(t);
        ph = u * (1.0f - 2.0f * t);
        v = z + dv * s;
        seed = s;
        ct = cosf(th);
        st = Sin(th, ct);
        cp = cosf(ph);
        sp = Sin(ph, cp);
        dst[i].x = ct * v;
        dst[i].y = st * v;
        dst[i].w = sp;
        dst[i].z = cp;
    }
}
