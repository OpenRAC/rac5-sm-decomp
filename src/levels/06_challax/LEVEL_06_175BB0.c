/* RAC5 role
 * Symbol: func_175BB0
 * Name: FindLockOnTarget
 * Kind: descriptive
 * Subsystem: Player / Targeting
 * Confidence: high
 * Behavior: Finds the best object to lock on inside a box-shaped field in
 *   front of the player. It takes the width, depth and height factors of the
 *   field times the range, collects the objects of both pools inside the
 *   bounds of that box, and drops those of the wrong mode, too near, too far,
 *   outside the height and depth limits or too steep. Each remaining object
 *   gets a score from its two angles, reduced by the current yaw and pitch,
 *   and its distance. The aim point of the best object is written to the
 *   output; returns 1 when one was found.
 * Evidence: func_111C80 gives the bounds of a rotated box and func_08E6F0
 *   collects from the two pools. The aim point is raised along the object's up
 *   axis by a height of the model entry. The caller's use of yaw and pitch is
 *   not established. One local vector is unused: the retail frame reserves
 *   these 16 bytes and no retail instruction touches them.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x175BB0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x175BB0 */
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x28];
    float height;
    char pad2C[0x34 - 0x2C];
} Entry;

typedef struct {
    char pad00[0x04];
    Entry *entries;
    char pad08[0x3C - 0x08];
    unsigned char raised;
    char pad3D[2];
    unsigned char mode;
} Model;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char entry;
} Object;

typedef struct {
    int pad00;
    Object *object;
} Node;

typedef struct { char pad00[0x68]; } Pool;

typedef struct { Vec3 right, up, forward; } Axes;
typedef struct { float width, depth, height; } Cone;

extern Pool D_0021C478[2];
extern Node **D_0021C548;

extern void func_111C80(Vec3 *, Vec3 *, Vec3 *, Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern int func_08E6F0(Node **, Pool *, Vec3 *, Vec3 *, int, int);
extern void *memset(void *, int, u32);
extern float sqrtf(float);
extern float asinf(float);
extern float fabsf(float);

static inline void Copy(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *v, const Vec4 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static inline void Raise(Vec3 *v, const Object *object, const Model *model)
{
    if (model->raised) {
        const Entry *entry = &model->entries[object->entry];

        AddScaled(v, &object->up, entry->height);
    }
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Dot4(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Scaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void SetVector(Vec3 *v, float x, float y, float z)
{
    *v = (Vec3) { x, y, z };
}

static inline float Below(float x)
{
    return (x - fabsf(x)) * 0.5f;
}

static inline float Above(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static inline Node **Gather(Vec3 *low, Vec3 *high, int mask, int filter)
{
    Node **out = D_0021C548;
    Pool *pool = D_0021C478;

    do {
        out += func_08E6F0(out, pool, low, high, mask, filter);
        pool++;
    } while (pool < D_0021C478 + 2);
    return out;
}

static inline void GetBox(Vec3 *low, Vec3 *high, Vec3 *center, Vec3 *extents, const Axes *axes)
{
    func_111C80(low, high, center, extents, &axes->right, &axes->up, &axes->forward);
}

int func_175BB0(Vec3 *out, Object *origin, const Axes *axes, const Cone *cone, float range, float yaw, float pitch)
{
    float width = cone->width;
    float depth = cone->depth;
    float height = cone->height;
    float limit = range * range;
    float best_score = 1.0e30f;
    Object *best = 0;
    Vec3 center;
    Vec3 low;
    Vec3 high;
    Vec3 extents;
    Vec3 size;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    Node **last;
    Node **list;
    Node **p;
    Node **end;
    int count;

    Copy(&center, &origin->position);
    memset(&size, 0, sizeof(size));
    SetVector(&size, width * range, height * range, range);
    extents = size;
    GetBox(&low, &high, &center, &extents, axes);
    last = Gather(&low, &high, 0xD69, 0x901);
    list = D_0021C548;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        Object *object = (*p)->object;
        Model *model = object->model;
        Vec3 delta;
        Vec3 direction;
        float distance;
        float side;
        float score;
        float a;
        float b;

        if (model->mode != 1)
            continue;
        Sub(&delta, &object->position, &origin->position);
        Raise(&delta, object, model);
        distance = LengthSquared(&delta);
        if (distance < 4.0f || distance > limit)
            continue;
        distance = Sqrt(distance);
        Scaled(&direction, &delta, 1.0f / distance);
        side = Dot(&direction, &axes->up);
        if (fabsf(side) > height)
            continue;
        if (Dot(&direction, &axes->forward) < depth)
            continue;
        if (fabsf(Dot4(&direction, &origin->up)) > 0.34202015f)
            continue;
        a = asinf(Dot(&direction, &axes->right));
        if (a < 0.0f && yaw < 0.0f)
            a = Below(a - yaw);
        else if (a > 0.0f && yaw > 0.0f)
            a = Above(a - yaw);
        b = asinf(side);
        if (b < 0.0f && pitch < 0.0f)
            b = Below(b - pitch);
        else if (b > 0.0f && pitch > 0.0f)
            b = Above(b - pitch);
        score = fabsf(a) * 10.0f + fabsf(b) * 5.0f + distance * 0.5f;
        if (!(best_score < score)) {
            best = object;
            best_score = score;
        }
    }
    if (best) {
        Copy(out, &best->position);
        Raise(out, best, best->model);
    }
    return best != 0;
}
