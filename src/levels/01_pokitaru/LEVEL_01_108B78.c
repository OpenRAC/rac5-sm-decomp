/* RAC5 role
 * Symbol: func_108B78
 * Name: StartPathSamples
 * Kind: descriptive
 * Subsystem: Paths / Sampling
 * Confidence: medium
 * Behavior: Attaches the object to its list, stores the two end points and
 *   the parameters of a path, and measures the distance between the points.
 *   The number of steps is that distance times the density plus one, at least
 *   1; it then calls the node update once per step with an even parameter from
 *   0 to 1.
 * Evidence: func_108D60 links the object to its list and func_108D80 runs
 *   the node callbacks with a pointer to the parameter. The use of the other
 *   stored parameters is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x108B78; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x108B78 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Params {
    float f00;
    int f04;
    float density;
    float f0C;
    float f10;
} Params;

typedef struct Path {
    Vec3 *from;
    Vec3 *to;
    float f08;
    float f0C;
    float f10;
    float f14;
    int f18;
} Path;

typedef struct Self {
    char pad_00[0x14];
    Path path;
} Self;

typedef struct Param {
    float t;
} Param;

extern float sqrtf(float x);
extern void func_108D60(void *a, void *b);
extern void func_108D80(Self *n, float *p, int flag);

static __inline__ float Normalize(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-7f)
        return 0.0f;
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

void func_108B78(Self *self, void *b, Vec3 *from, Vec3 *to, Params *p)
{
    Path *path;
    Vec3 d;
    float len;
    float step;
    int n;
    int i;
    Param arg;

    func_108D60(self, b);
    path = &self->path;
    path->from = from;
    path->to = to;
    path->f18 = p->f04;
    path->f08 = p->f00;
    path->f0C = 0.0f;
    path->f10 = p->f0C;
    path->f14 = p->f10;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    len = Normalize(&d);
    n = (int)(len * p->density) + 1;
    if (n <= 0)
        n = 1;
    step = 1.0f / (float)n;
    for (i = 0; i <= n; i++) {
        arg.t = (float)i * step;
        func_108D80(self, &arg.t, 0);
    }
}
