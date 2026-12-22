/* RAC5 role
 * Symbol: func_18BDB0
 * Name: PlaceOnRandomPathPoint
 * Kind: descriptive
 * Subsystem: Medical Outpost / Path following
 * Confidence: high
 * Behavior: Chooses a random point of the path, or point 0 when the path is
 *   empty, and copies it to the object position. It builds an orthonormal
 *   frame whose first axis runs along the path segment next to that point,
 *   using the vector D_00206D88 as the second reference for the cross product,
 *   and stores that direction, or its opposite when the point is not the last
 *   one, in the object state at 0x18. The three axes are then multiplied by
 *   the length that the third axis had on entry.
 * Evidence: rand is reduced modulo the point count stored in the path, the
 *   neighbor is the previous point only for the last index, and sqrtf supplies
 *   the lengths of both normalizations. The caller is not described yet, so
 *   the kind of object is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18BDB0; one complete USA placement
 */

/* LEVEL_05.REL:0x18BDB0 */
typedef struct PathData {
    char pad00[4];
    float (*points)[4];
    char pad08[0xC];
    unsigned short count;
} PathData;

typedef struct Object {
    float right[4];
    float up[4];
    float forward[4];
    float pos[4];
    char pad40[0x18];
    float *state;
} Object;

extern const float D_00206D88[3];

extern int rand(void);
extern float sqrtf(float x);

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ void Negate3(float *out, const float *a)
{
    out[0] = -a[0];
    out[1] = -a[1];
    out[2] = -a[2];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Scale3(float *v, float s)
{
    v[0] = v[0] * s;
    v[1] = v[1] * s;
    v[2] = v[2] * s;
}

static __inline__ void Cross3(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ float Length3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ void Normalize3(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

void func_18BDB0(Object *o, PathData **ref)
{
    PathData *path = *ref;
    float *state = o->state;
    float *point;
    float *next;
    float scale;
    int count = path->count;
    int index;
    int last;

    if (count)
        index = rand() % count;
    else
        index = 0;
    last = index == path->count - 1;
    point = path->points[index];
    next = last ? path->points[index - 1] : path->points[index + 1];
    Copy3(o->pos, point);
    scale = Length3(o->forward);
    if (last)
        Sub3(o->right, next, point);
    else
        Sub3(o->right, point, next);
    Normalize3(o->right);
    Cross3(o->forward, o->right, D_00206D88);
    Normalize3(o->forward);
    Cross3(o->up, o->forward, o->right);
    if (last)
        Copy3(state + 6, o->right);
    else
        Negate3(state + 6, o->right);
    Scale3(o->right, scale);
    Scale3(o->up, scale);
    Scale3(o->forward, scale);
}
