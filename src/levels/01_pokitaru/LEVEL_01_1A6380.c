/* RAC5 role
 * Symbol: func_1A6380
 * Name: ActivateSharkagatorFin
 * Kind: descriptive
 * Subsystem: Enemies / Sharkagator
 * Confidence: high
 * Behavior: Prepares a sharkagator fin when it is activated. It turns the
 *   path offset into a pointer, moves the fin to the first path point and
 *   turns it along the first path segment; it returns 0 when there is no path
 *   or the segment has no horizontal length. It then draws a random phase and
 *   a random period between one and one and a half seconds for a tilt of up to
 *   seven degrees, rebuilds the matrix with the tilt, lowers the fin by a half
 *   or a whole unit depending on its state and returns 1.
 * Evidence: It is the activate callback of the SharkagatorFin class. The
 *   rate is a full turn divided by the period and by 30 frames, D_00206D94 is
 *   the base of the relocated references and D_00217E88 the up vector. The
 *   meaning of states 0 and 3 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A6380; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1A6380 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mtx {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Mtx;

typedef struct Path {
    int count;
    Vec4 *points;
} Path;

typedef struct Params {
    char pad00[0x10];
    float heading[2];
    Path *path;
    char pad1C[0x1C];
    float phase;
    float rate;
    unsigned char active;
} Params;

typedef struct Actor {
    Mtx mat;
    char pad40[5];
    unsigned char state;
    char pad46[0x54 - 0x46];
    Params *params;
    char pad58[0xC];
    unsigned int flags;
    char pad68[0xE];
    unsigned char b76;
    unsigned char alpha;
} Actor;

extern unsigned int D_00206D94;
extern Vec3 D_00217E88;

extern float sqrtf(float x);
extern float sinf(float x);
extern int rand(void);

static inline int ResolvePath(Path **slot)
{
    if (*slot == 0)
        return 0;
    *slot = (Path *)(D_00206D94 + (unsigned int)*slot);
    return 1;
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float SetLength2D(Vec3 *v, float length)
{
    float sq = v->x * v->x + v->z * v->z;
    float len;

    if (sq < 2.3841858e-07f)
        return 0.0f;
    len = sqrtf(sq);
    sq = length / len;
    v->x = sq * v->x;
    v->z = sq * v->z;
    return len;
}

static inline float Vary(float base, float spread)
{
    return base + spread * ((float)rand() * 4.656612873077393e-10f);
}

static inline void SetHeight(Vec3 *v, float y)
{
    v->y = y;
}

static inline void Scale2D(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static inline void Flatten(float *out, Vec3 *in)
{
    out[0] = in->x;
    out[1] = in->z;
}

static inline float Complement(float x)
{
    float sq = x * x;

    return sqrtf(1.0f - sq);
}

static inline void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void CompleteBasis(Mtx *m, Vec3 *up)
{
    Cross((Vec3 *)&m->x, up, (Vec3 *)&m->z);
    m->x.w = 0.0f;
    Normalize((Vec3 *)&m->x);
    Cross((Vec3 *)&m->y, (Vec3 *)&m->z, (Vec3 *)&m->x);
    m->y.w = 0.0f;
}

int func_1A6380(Actor *actor)
{
    Params *params = actor->params;
    Path *path;

    if (!ResolvePath(&params->path))
        return 0;
    path = params->path;
    Copy((Vec3 *)&actor->mat.w, (Vec3 *)&path->points[0]);
    Sub((Vec3 *)&actor->mat.z, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
    if (SetLength2D((Vec3 *)&actor->mat.z, 1.0f) == 0.0f)
        return 0;
    params->phase = Vary(0.0f, 6.2831855f);
    params->rate = 6.2831855f / Vary(1.0f, 0.5f) * 0.033333335f;
    SetHeight((Vec3 *)&actor->mat.z, sinf(params->phase) * 0.12186934f);
    Scale2D((Vec3 *)&actor->mat.z, Complement(actor->mat.z.y));
    params->phase += params->rate;
    if (params->phase > 6.2831855f)
        params->phase -= 6.2831855f;
    CompleteBasis(&actor->mat, &D_00217E88);
    Flatten(params->heading, (Vec3 *)&actor->mat.z);
    params->active = 1;
    if (actor->state == 0 || actor->state == 3) {
        actor->mat.w.y += -0.5f;
        if (actor->state == 3)
            actor->flags |= 0x20;
    } else {
        actor->mat.w.y += -1.0f;
    }
    actor->b76 = 0x4A;
    actor->alpha = 0x40;
    return 1;
}
