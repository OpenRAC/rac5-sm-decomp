/* RAC5 role
 * Symbol: func_1827D0
 * Name: TrackTurretAim
 * Kind: inferred
 * Subsystem: Weapons / Turret aim
 * Confidence: medium
 * Behavior: Builds a direction from a heading and a pitch, moves it from the
 *   barrel frame into the frame of the matrix and probes the scene at the
 *   muzzle point. In test mode it returns 1 when the probe is blocked at a
 *   distance above 0.48, otherwise the result of a ray test from the pivot to
 *   the muzzle. Without test mode it turns a probe hit into a heading and a
 *   pitch limited to 60 and 26 degrees, writes both angles and returns whether
 *   the probe hit.
 * Evidence: func_01F910 is the accepted clip probe step, func_020A48 the
 *   accepted ray test and func_124788 the accepted conversion of a vector into
 *   yaw and pitch. D_0023BF68 and D_0023BF78 are a constant offset and matrix.
 *   The owning object of the barrel is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1827D0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1827D0 */
typedef struct Vector {
    float x, y, z, w;
} Vector;

typedef struct Matrix {
    float m[4][4];
} Matrix;

typedef struct SweepHit {
    float data[5];
    int flags[3];
} SweepHit;

typedef struct RayHit {
    short prefix[6];
    unsigned short flags;
    short details[5];
} RayHit;

extern Vector D_0023BF68;
extern Matrix D_0023BF78;

extern "C" void func_123DF0(Vector *out, Matrix *m, Vector *in);
extern "C" void func_123F28(Vector *out, Matrix *m, Vector *in);
extern "C" void func_124060(Vector *out, Matrix *m, Vector *in);
extern "C" void func_125070(Vector *out, Matrix *m, Vector *in, int unused);
extern "C" void func_124CD0(Vector *out, Matrix *m, Vector *in, int unused);
extern "C" void func_124788(float *yaw, float *pitch, Vector *v);
extern "C" int func_01F910(Vector *out, Vector *point, Vector *push, Vector *delta, float *distance, SweepHit *hit, Vector *from,
                       float radius, int include, int exclude, int unused);
extern "C" int func_020A48(float distance, float *output, RayHit *contact, Vector *origin, Vector *direction, int include,
                       int exclude, int unused);
extern "C" float cosf(float);
extern "C" float sqrtf(float);
extern "C" float fabsf(float);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(Vector *a, Vector *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Length(Vector *v)
{
    return Sqrt(Dot(v, v));
}

static inline void Scale(Vector *v, float k)
{
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static inline void Add(Vector *out, Vector *a, Vector *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vector *out, Vector *a, Vector *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline unsigned char Normalize(Vector *v)
{
    float length = Dot(v, v);

    if (length < 2.3841858e-07f)
        return 0;
    length = Sqrt(length);
    Scale(v, 1.0f / length);
    return 1;
}

static inline float Sin(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static inline void Direction(Vector *out, float heading, float pitch)
{
    float heading_cos = cosf(heading);
    float heading_sin = Sin(heading, heading_cos);
    float pitch_cos = cosf(pitch);
    float pitch_sin = Sin(pitch, pitch_cos);

    out->x = pitch_cos * heading_sin;
    out->y = -pitch_sin;
    out->z = pitch_cos * heading_cos;
}

static inline float Limit(float angle, float limit)
{
    float high = fabsf(angle + limit);
    float sum = (angle - limit) + high;
    float rest = fabsf(2.0f * limit - sum);

    return ((sum + 2.0f * limit) - rest) * 0.25f;
}

extern "C" int func_1827D0(Matrix *matrix, int test_only, float *out_heading, float *out_pitch, float heading, float pitch)
{
    Vector direction;
    Vector local;
    Vector translated;
    Vector world;
    Vector adjusted;
    Vector contact;
    Vector push;
    Vector delta;
    SweepHit sweep;
    float distance;
    int hit;

    Direction(&direction, heading, pitch);
    func_123DF0(&local, &D_0023BF78, &direction);
    Scale(&local, 0.9219544f);
    Add(&translated, &D_0023BF68, &local);
    func_124060(&world, matrix, &translated);
    hit = func_01F910(&adjusted, &contact, &push, &delta, &distance, &sweep, &world, 0.4f, 0x4868, 0x4000, 0);
    if (test_only) {
        Vector origin;
        Vector ray;
        RayHit info;
        float hit_distance;
        float length;

        if (hit && distance - 0.4f > 0.080000006f)
            return 1;
        func_123F28(&ray, matrix, &local);
        Sub(&origin, &world, &ray);
        length = Length(&ray);
        Scale(&ray, 1.0f / length);
        return func_020A48(length, &hit_distance, &info, &origin, &ray, 0x4868, 0x4000, 0);
    }
    if (hit) {
        Vector corrected;
        Vector relative;
        Vector aim;

        func_125070(&corrected, matrix, &adjusted, 0);
        Sub(&relative, &corrected, &D_0023BF68);
        func_124CD0(&aim, &D_0023BF78, &relative, 0);
        if (Normalize(&aim)) {
            func_124788(&heading, &pitch, &aim);
            heading = Limit(heading, 1.0471976f);
            pitch = Limit(pitch, 0.45378563f);
        }
    }
    *out_heading = heading;
    *out_pitch = pitch;
    return hit;
}
