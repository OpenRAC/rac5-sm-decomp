/* RAC5 role
 * Symbol: func_0315A8
 * Name: PlaceFrameAtPathStart
 * Kind: descriptive
 * Subsystem: Path / Setup
 * Confidence: high
 * Behavior: Moves a frame to the first point of a path and turns it level
 *   towards the second point: the forward axis is the normalized flat
 *   direction, the right and up axes follow from a fixed up vector. It sets a
 *   byte to 1 and returns the X and Z of the second point.
 * Evidence: The path points are 16 bytes apart, the right axis is a cross
 *   product with the vector D_00220E08, and the position row is a copy of the
 *   first point. The meaning of the byte is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0315A8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0315A8 */
typedef struct Mat { float r0[4]; float r1[4]; float r2[4]; float r3[4]; } Mat;
typedef struct Path { char pad0[4]; float *pts; } Path;

extern float D_00220E08[3];
extern float sqrtf(float);

static __inline__ void Copy3(float *o, float *a)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

static __inline__ void Cross3(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Normalize3(float *v)
{
    float l;
    float r;

    l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (!(l < 2.3841858e-7f)) {
        r = 1.0f / sqrtf(l);
        v[0] = v[0] * r;
        v[1] = v[1] * r;
        v[2] = v[2] * r;
    }
}

static __inline__ void NormalizeXZ(float *d)
{
    float l;

    l = d[0] * d[0] + d[2] * d[2];
    if (!(l < 2.3841858e-7f)) {
        l = 1.0f / sqrtf(l);
        d[0] = l * d[0];
        d[2] = l * d[2];
    }
}

static __inline__ void ClearW(Mat *m)
{
    m->r0[3] = 0.0f;
    m->r1[3] = 0.0f;
    m->r2[3] = 0.0f;
    m->r3[3] = 1.0f;
}

void func_0315A8(float *out, Mat *f, Path *p, unsigned char *flag)
{
    float *pts;
    float *d;

    d = f->r2;
    Copy3(f->r3, p->pts);
    pts = p->pts;
    d[0] = pts[4] - pts[0];
    d[2] = pts[6] - pts[2];
    f->r2[1] = 0.0f;
    NormalizeXZ(d);
    ClearW(f);
    Cross3(f->r0, D_00220E08, f->r2);
    f->r0[3] = 0.0f;
    Normalize3(f->r0);
    Cross3(f->r1, f->r2, f->r0);
    f->r1[3] = 0.0f;
    *flag = 1;
    pts = p->pts;
    out[0] = pts[4];
    out[1] = pts[6];
}
