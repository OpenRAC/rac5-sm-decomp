/* RAC5 role
 * Symbol: func_1E7DC0
 * Name: StartSteppedBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Sets up a beam effect between two points and emits its steps. It
 *   stores the two end points and the given settings with the default color,
 *   computes the number of steps from the distance times a density, at least
 *   one, and emits each step with its fraction of the way from 0 to 1.
 * Evidence: func_1075F8 prepares the effect from a configuration and
 *   func_107618 is called once per step with the fraction. The caller
 *   LEVEL_01_194BA0 passes the same argument list. The meaning of the passed
 *   settings is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1E7DC0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1E7DC0 */
typedef union Value {
    float f;
    int i;
} Value;

typedef struct Settings {
    char pad00[0x14];
    const float *from;
    const float *to;
    void *f1C;
    void *f20;
    float color[3];
    float f30;
    int f34;
    int f38;
    void *f3C;
    int f40;
} Settings;

typedef struct Beam {
    char pad00[0x14];
    Settings settings;
} Beam;

extern const float D_00230D58[3];

extern float sqrtf(float x);
extern void func_1075F8(void *a, void *b);
extern void func_107618(Beam *n, float *p, int flag);

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ float Normalize3(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float root;
    float inv;

    if (len < 2.3841858e-07f)
        return 0.0f;
    root = sqrtf(len);
    inv = 1.0f / root;
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
    return root;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ void Configure(Settings *s, const float *from, const float *to, void *a, void *b, int c, float x,
                                 int d, void *e)
{
    s->f40 = d;
    s->f1C = a;
    s->f20 = b;
    s->f30 = x;
    s->f38 = c;
    s->f3C = e;
    s->to = to;
    s->f34 = 0;
    s->from = from;
    Copy3(s->color, D_00230D58);
}

void func_1E7DC0(Beam *beam, void *config, const float *from, const float *to, void *a, void *b, int c, float x,
                 int d, float density, void *e)
{
    float dir[3];
    float steps;
    float one;
    float step;
    Value t;
    int count;
    int i;

    func_1075F8(beam, config);
    Configure(&beam->settings, from, to, a, b, c, x, d, e);
    Sub3(dir, from, to);
    steps = Normalize3(dir) * density;
    one = 1.0f;
    count = (int)*Max(&steps, &one);
    step = 1.0f / (float)count;
    for (i = 0; i < count; i++) {
        t.f = (float)i * step;
        func_107618(beam, &t.f, 0);
    }
}
