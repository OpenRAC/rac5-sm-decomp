/* USA LEVEL_08.REL:0x18D600. Exact with gnu-ee-trial-divpad-blockmove, flags -fno-strength-reduce.
 * The normalize keeps 1.0f in a local and stores the reciprocal back into the length, which gives retail's FP registers.
 */
extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);

typedef struct Cam {
    char pad_00[0x30];
    float pos[3];
} Cam;

typedef struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x18];
    float *out;
} Obj;

extern Cam D_002843D0;
extern float D_00261B08[3];

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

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

void func_18D600(float a, float b, float c, Obj *o)
{
    float d[4];
    float side[4];
    float *out;
    Cam *cam;
    float len;
    float one = 1.0f;
    float root;
    float inv;
    float ang;
    float r;
    float cs;
    float sn;

    cam = &D_002843D0;
    out = o->out;
    Sub3(d, o->pos, cam->pos);
    d[1] = 0.0f;
    len = d[0] * d[0] + d[2] * d[2];
    if (!(len < 2.3841858e-07f)) {
        root = sqrtf(len);
        len = one / root;
        d[0] = len * d[0];
        d[2] = len * d[2];
    }
    Cross3(side, d, D_00261B08);
    ang = RandRange(-c, c);
    r = RandRange(a, b);
    cs = cosf(ang);
    sn = sqrtf(1.0f - cs * cs);
    if (ang < 0.0f) {
        sn = -sn;
    }
    out[0] = o->pos[0] + d[0] * (cs * r);
    out[1] = o->pos[2] + d[2] * (cs * r);
    out[0] = out[0] + side[0] * (sn * r);
    out[1] = out[1] + side[2] * (sn * r);
}
