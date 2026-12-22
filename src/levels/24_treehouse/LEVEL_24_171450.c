/* RAC5 role
 * Symbol: func_171450
 * Name: TurnMatrixToward
 * Kind: descriptive
 * Subsystem: Vector math / Orientation
 * Confidence: high
 * Behavior: Computes the unit direction from the position of a matrix to a
 *   target point and compares it with the forward axis. When the cosine is at
 *   or above the limit the forward axis is set to the direction and 0 is
 *   returned. Otherwise the forward axis is turned by one step, after the
 *   height difference is dropped when the target lies behind, and 1 is
 *   returned. In both cases the right and up axes are rebuilt from the fixed
 *   up vector.
 * Evidence: func_11BE80 takes two directions and an amount and writes a new
 *   direction, which is normalized here; D_001E8C08 is the vector used for the
 *   first cross product. No accepted caller was found.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x171450; one complete USA placement
 */

/* LEVEL_24.REL:0x171450 */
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

extern Vec3 D_001E8C08;

extern float sqrtf(float x);
extern void func_11BE80(Vec3 *out, Vec3 *from, Vec3 *to, float t);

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

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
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

int func_171450(Mtx *m, Vec3 *target, float step, float limit)
{
    Vec3 way;
    Vec3 dir;
    float dot;

    Sub(&way, target, (Vec3 *)&m->w);
    Normalize(&way);
    dot = Dot((Vec3 *)&m->z, &way);
    if (dot < limit) {
        if (dot < 0.0f) {
            way.y = 0.0f;
            Normalize(&way);
        }
        func_11BE80(&dir, (Vec3 *)&m->z, &way, step);
        Normalize(&dir);
        Copy((Vec3 *)&m->z, &dir);
        CompleteBasis(m, &D_001E8C08);
        return 1;
    }
    Copy((Vec3 *)&m->z, &way);
    CompleteBasis(m, &D_001E8C08);
    return 0;
}
