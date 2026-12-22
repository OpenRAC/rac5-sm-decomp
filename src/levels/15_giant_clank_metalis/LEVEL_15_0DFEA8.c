/* RAC5 role
 * Symbol: func_0DFEA8
 * Name: SweepPointInLocalFrame
 * Kind: inferred
 * Subsystem: Collision / Sweep
 * Confidence: low
 * Behavior: Rotates a point by three row vectors, scales a second vector by
 *   a factor and passes both to func_0DF890. When that test succeeds, its
 *   output vector is divided by the square root of the factor, stored in the
 *   output argument and 1 is returned; otherwise 0 is returned.
 * Evidence: The three rows, the untouched arguments and both local vectors
 *   are forwarded to func_0DF890, whose result decides the return value. The
 *   geometric meaning of the forwarded test is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DFEA8, LEVEL_21.REL + 0x0DFEA8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DFEA8 */
extern float sqrtf(float x);
extern int func_0DF890(int a0, float *out, int a2, float *v, int t0, float *w, float *b, float *c, float *d, float f12, float f13);

static __inline__ void MulRows(float *r, float *a, float *b, float *c, float *d)
{
    r[0] = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    r[1] = a[0] * c[0] + a[1] * c[1] + a[2] * c[2];
    r[2] = a[0] * d[0] + a[1] * d[1] + a[2] * d[2];
}

static __inline__ void Scale(float *r, float s, float *a)
{
    r[0] = s * a[0];
    r[1] = s * a[1];
    r[2] = s * a[2];
}

int func_0DFEA8(int a0, float *out, int a2, float *a, int t0, float *f, float *b, float *c, float *d, float f12, float s)
{
    float v[3];
    float w[3];
    float tmp[3];
    float inv;

    MulRows(v, a, b, c, d);
    Scale(w, s, f);
    if (func_0DF890(a0, tmp, a2, v, t0, w, b, c, d, f12, s) == 0) {
        return 0;
    }
    inv = 1.0f / sqrtf(s);
    Scale(out, inv, tmp);
    return 1;
}
