/* RAC5 role
 * Symbol: func_166620
 * Name: MoveAlongPathStep
 * Kind: descriptive
 * Subsystem: Paths / Actor movement
 * Confidence: high
 * Behavior: Moves an object along the current segment of its path. The
 *   position is interpolated between two neighboring path points with a smooth
 *   step curve of the time at 0x4C, clamped near both ends. The forward axis
 *   is then set to the unit direction from the new position back to the source
 *   position, and the right and up axes are rebuilt from it with D_0022CE08 as
 *   the vertical axis. The time grows by 0.01 and the result is 1 when it
 *   exceeds 1, else 0.
 * Evidence: The point index is at 0x5D of the state and the points have 16
 *   bytes each. The caller LEVEL_02:0x165F70 calls LEVEL_02:0x166B00, which
 *   starts the next segment, when the result is 1. What the source object at 8
 *   of the state is was not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x166620; one complete USA placement
 */

/* LEVEL_02.REL:0x166620 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int w_00;
    Vec4 *points_04;
} Path;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Source;

typedef struct {
    char pad_00[8];
    Source *source_08;
    char pad_0C[0x10];
    Path *path_1C;
    char pad_20[0x2C];
    float time_4C;
    char pad_50[0xD];
    unsigned char point_5D;
} State;

typedef struct {
    Vec4 right_00;
    Vec4 up_10;
    Vec4 dir_20;
    Vec4 pos_30;
    char pad_40[0x14];
    State *state_54;
} Obj;

extern Vec3 D_0022CE08;

extern float sqrtf(float x);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (sq < 2.3841858e-07f) {
        return;
    }
    len = sqrtf(sq);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ float Ease(float *a, float *b, float t)
{
    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static __inline__ void EaseVec(Vec3 *out, Vec3 *a, Vec3 *b, float t)
{
    out->x = Ease(&a->x, &b->x, t);
    out->y = Ease(&a->y, &b->y, t);
    out->z = Ease(&a->z, &b->z, t);
}

static __inline__ void EaseStep(Vec3 *out, Vec4 *points, int point, float t)
{
    EaseVec(out, (Vec3 *)&points[point - 1], (Vec3 *)&points[point], t);
}

int func_166620(Obj *o)
{
    State *s = o->state_54;
    Vec3 old;
    Vec3 dir;
    Path *path;
    int point;

    path = s->path_1C;
    point = s->point_5D;
    CopyVec(&old, &s->source_08->pos_30);
    EaseStep((Vec3 *)&o->pos_30, path->points_04, point, s->time_4C);
    Sub(&dir, &old, (Vec3 *)&o->pos_30);
    Normalize(&dir);
    CopyVec((Vec3 *)&o->dir_20, &dir);
    Cross((Vec3 *)&o->right_00, &D_0022CE08, (Vec3 *)&o->dir_20);
    Normalize((Vec3 *)&o->right_00);
    Cross((Vec3 *)&o->up_10, (Vec3 *)&o->dir_20, (Vec3 *)&o->right_00);
    Normalize((Vec3 *)&o->up_10);
    s->time_4C += 0.010000001f;
    return s->time_4C > 1.0f;
}
