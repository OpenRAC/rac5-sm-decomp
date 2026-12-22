/* RAC5 role
 * Symbol: func_11D5D0
 * Name: SpawnDebrisPiece
 * Kind: descriptive
 * Subsystem: Giant Clank / Debris effects
 * Confidence: medium
 * Behavior: Takes one debris record from an emitter and returns it, or 0
 *   when none is free. The start velocity is a random direction inside the
 *   emitter's cone, turned by the caller's matrix and tilted so that it stays
 *   at least 60 degrees away from the line to the view matrix D_002F3D98. It
 *   also sets the lifetime, scale, kind, an optional random size with its
 *   offset point, and a random spin.
 * Evidence: func_080558 is the free-record allocator, func_0E6C80 builds a
 *   direction on a cone, func_0EBC60 builds the perpendicular vectors and
 *   func_0E9C78 stores a rotation from an axis and angle. LEVEL_15_100E08
 *   spawns one record per emitter with it. The meaning of the kind value is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11D5D0, LEVEL_21.REL + 0x11D5D0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11D5D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[9];
    Vec3 pos;
} Mat43;

typedef struct {
    Vec3 left;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    float life_00;
    char pad_04[4];
    float speed_lo_08;
    float speed_hi_0C;
    float cone_10;
    float spin_lo_14;
    float spin_hi_18;
} Config;

typedef struct {
    char pad_00[0xE4];
    Config *config_E4;
    char pad_E8[4];
    Vec3 trail_EC;
    char pad_F8[4];
    Vec3 center_FC;
    Vec3 axis_108;
} Emitter;

typedef struct {
    char pad_00[0x30];
    float spin_30[4];
    char pad_40[0x14];
    Vec3 velocity_54;
    float life_60;
    float scale_64;
    float ground_68;
    int kind_6C;
    int count_70;
    float size_74;
    Vec3 tail_78;
} Debris;

extern Mat43 D_002F3D98;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern Debris *func_080558(int *count, Emitter *emitter, int requested);
extern void func_0E6C80(Vec3 *out, Vec3 *axis, float cosine, float angle);
extern void func_0EA938(Vec3 *out, Mat43 *m, Vec3 *v);
extern void func_0EBC60(Vec3 *left, Vec3 *up, Vec3 *forward, Vec3 *hint);
extern void func_0EC9F8(Debris *o, int unused, Mat43 *m, float x, float y, float z);
extern void func_0EABF0(Vec3 *out, Debris *o, Vec3 *v);
extern void func_0E6620(Vec3 *out, float a, float b);
extern void func_0E9C78(float *out, Vec3 *axis, float angle);

/* One step of the 16807 minimal random generator, on a float seed. */
static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Between(float seed, float lo, float hi)
{
    return lo + (hi - lo) * (seed * 4.6566129e-10f);
}

static __inline__ float Range(float seed, float lo, float hi)
{
    return seed * ((hi - lo) * 4.6566129e-10f) + lo;
}

/* Picks a random unit vector within a cone around an axis. */
static __inline__ void RandomInCone(Vec3 *out, Vec3 *axis, float cosine)
{
    float seed = (float)rand();

    func_0E6C80(out, axis, Between(seed, cosine, 1.0f), NextSeed(seed) * 2.925836239953128e-09f - 3.1415927f);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float seed = (float)rand();

    func_0E6620(out, seed, NextSeed(seed));
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *o, float k, Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void Copy(Vec3 *o, Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned char Normalize(Vec3 *o, Vec3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.3841858e-07f) {
        return 0;
    }
    inv = 1.0f / Sqrt(len2);
    o->x = inv * v->x;
    o->y = inv * v->y;
    o->z = inv * v->z;
    return 1;
}

/* Rebuilds a unit vector at 30 or 150 degrees from an axis, in the plane of the two. */
static __inline__ void Tilt(Vec3 *dir, Vec3 *axis, float limit)
{
    Basis basis;

    func_0EBC60(&basis.left, &basis.up, axis, dir);
    Copy(&basis.forward, axis);
    dir->x = axis->x * limit + basis.up.x * 0.8660254f;
    dir->y = axis->y * limit + basis.up.y * 0.8660254f;
    dir->z = axis->z * limit + basis.up.z * 0.8660254f;
}

Debris *func_11D5D0(Emitter *emitter, Mat43 *m, int kind, float scale)
{
    Vec3 local;
    Vec3 dir;
    Vec3 delta;
    Vec3 away;
    Config *config;
    Mat43 *view;
    Debris *o;
    int count;
    float first;
    float second;
    float speed;
    float dot;

    config = emitter->config_E4;
    o = func_080558(&count, emitter, 1);
    if (count == 0) {
        return 0;
    }
    first = (float)rand();
    second = NextSeed(first);
    RandomInCone(&local, &emitter->axis_108, config->cone_10);
    func_0EA938(&dir, m, &local);
    view = &D_002F3D98;
    Sub(&delta, &m->pos, &view->pos);
    if (Normalize(&away, &delta)) {
        dot = Dot(&dir, &away);
        if (dot < -0.5f) {
            Tilt(&dir, &away, -0.5f);
        } else if (dot > 0.5f) {
            Tilt(&dir, &away, 0.5f);
        }
    }
    {
        Vec3 offset;
        Vec3 v;

        speed = Between(first, config->speed_lo_08, config->speed_hi_0C);
        Scale(&o->velocity_54, speed, &dir);
        o->life_60 = config->life_00;
        Scale(&offset, scale, &emitter->center_FC);
        func_0EC9F8(o, 0, m, offset.x, offset.y, offset.z);
        o->scale_64 = scale;
        o->ground_68 = 1.0e30f;
        o->kind_6C = kind;
        o->count_70 = 0;
        if (kind != -1) {
            o->size_74 = scale * Range(NextSeed(second), 0.0f, 0.5f);
            Scale(&v, o->size_74, &emitter->trail_EC);
            func_0EABF0(&o->tail_78, o, &v);
        }
        RandomDirection(&v);
        func_0E9C78(o->spin_30, &v, Between(second, config->spin_lo_14, config->spin_hi_18));
    }
    return o;
}
