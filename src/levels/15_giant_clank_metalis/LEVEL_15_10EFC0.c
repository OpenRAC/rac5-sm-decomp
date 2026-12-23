/* RAC5 role
 * Symbol: func_10EFC0
 * Name: SetupBeam
 * Kind: descriptive
 * Subsystem: Effects / Beams
 * Confidence: high
 * Behavior: Prepares a beam between two stored end points. It computes the
 *   direction, with a fallback axis for a zero length, asks func_0E5AD8 for
 *   the travel time and ramp share from the length, speed and acceleration,
 *   and stores the rates and easing terms. It then builds an orientation
 *   matrix, copies the first point as the origin and starts the particle ring
 *   and the glow of the beam's class record.
 * Evidence: The speed and acceleration are the two floats at 0x0C and 0x10
 *   of the class record. The calls to func_0FCE60, func_0FD520, func_0FE8D8
 *   and func_0FE850 use the same records as the accepted sources next to it.
 *   Which weapon or object owns the beam is still unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10EFC0, LEVEL_21.REL + 0x10EFC0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10EFC0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 x;
    Vec3 y;
    Vec3 z;
} Mat3;

typedef struct {
    char pad00[0x0C];
    float speed;
    float accel;
    char pad14[0x58 - 0x14];
    int glow[(0xCC - 0x58) / 4];
    char preset[4];
} Cfg;

typedef struct {
    char pad00[0x0C];
    float time;
    float rate;
    float split;
    float inv_split;
    float inv_rest;
    Vec3 delta;
    unsigned char done;
    char pad2D[3];
    float bias;
    float scale;
    char pad38[4];
    Mat3 basis;
    Vec3 origin;
    char pad6C[0xFC - 0x6C];
    char ring[0x20C - 0xFC];
    Vec3 p0;
    Vec3 p1;
    char pad224[0x244 - 0x224];
    char slot[0x2D4 - 0x244];
    Cfg *cfg;
    char pad2D8[0x3B8 - 0x2D8];
    float fade;
} Obj;

extern Mat3 D_002F3D68;
extern float sqrtf(float x);

extern void func_0E5AD8(float *ramp, float *pa, float *pb, float dist, float lim, float acc);
extern void func_0EB9C8(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);
extern void func_0E96C8(Mat3 *dst, Mat3 *src);
extern int *func_0FCE60(char *ring, void (*callback)(void *out, void *entry, float scale));
extern void func_0FD520(int *entry, char *preset);
extern void func_0FE8D8(char *object, int *state, int enabled);
extern void func_0FE850(char *a, int *b, float p0, float p1);
extern void func_0FD598(void *out, void *entry, float scale);

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void Set3(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float Length3(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(Vec3 *d, const Vec3 *v, const Vec3 *def)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 2.3841858e-7f) {
        Set3(d, def->x, def->y, def->z);
    } else {
        float inv = 1.0f / sqrtf(len2);

        Set3(d, inv * v->x, inv * v->y, inv * v->z);
    }
}

static __inline__ void MakeBasis(Mat3 *m, Vec3 *d, Mat3 *axes)
{
    func_0EB9C8(&m->x, &m->y, d, &axes->y, &axes->x);
}

static __inline__ void Ease(float *scale, float *bias, float t)
{
    float k = 1.0f / (1.0f - t);

    *scale = k;
    *bias = -t * k;
}

void func_10EFC0(Obj *o)
{
    Cfg *cfg;
    Vec3 v;
    Vec3 d;
    Mat3 m;
    float r0;
    float r1;
    float r2;
    float rate;
    float scale;
    float bias;
    float lim;
    float acc;
    float dist;
    Mat3 *axes = &D_002F3D68;

    cfg = o->cfg;
    Sub3(&v, &o->p1, &o->p0);
    NormalizeOr(&d, &v, &axes->z);
    lim = cfg->speed;
    acc = cfg->accel;
    dist = Length3(&v);
    func_0E5AD8(&r0, &r1, &r2, dist, lim, acc);
    rate = 1.0f / r1;
    Ease(&scale, &bias, r0 * rate);
    MakeBasis(&m, &d, axes);
    Set3(&m.z, d.x, d.y, d.z);
    o->inv_split = 1.0f / r2;
    o->rate = rate;
    o->split = r2;
    o->time = 0.0f;
    o->inv_rest = 1.0f / (2.0f - r2);
    o->delta = v;
    o->bias = bias;
    o->scale = scale;
    o->done = 0;
    func_0E96C8(&o->basis, &m);
    Copy3(&o->origin, &o->p0);
    func_0FD520(func_0FCE60(o->ring, func_0FD598), cfg->preset);
    func_0FE8D8(o->slot, o->cfg->glow, 1);
    func_0FE850(o->slot, o->cfg->glow, 0.0f, 1.0f);
    o->fade = 1.0f;
}
