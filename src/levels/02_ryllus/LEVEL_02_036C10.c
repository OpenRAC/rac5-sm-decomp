/* RAC5 role
 * Symbol: func_036C10
 * Name: PushBodyPairOutOfWorld
 * Kind: descriptive
 * Subsystem: Collision / Response
 * Confidence: medium
 * Behavior: Takes the middle of two bodies and tests a sphere of radius 0.5
 *   around it against the collision mesh. On a hit it builds a correction (a
 *   vertical lift on flat ground, otherwise a push along the contact direction
 *   or the surface normal) and adds it to the positions of both bodies.
 * Evidence: func_1611B0 gives a position for each body of the pair and
 *   func_11A1D8 fills the distance, the hit point and the normal for the mesh
 *   in D_0021BD5C. The 0.9 test on the vertical part of the normal separates
 *   ground from walls. What the two bodies are is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x036C10; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x036C10 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Body;

typedef struct {
    char pad_00[4];
    Body *first;
    Body *second;
} Pair;

typedef struct {
    char pad_00[0x58];
    Pair *pair;
} Object;

extern Vec3 D_0022CDF8;
extern void *D_0021BD5C;
extern float sqrtf(float x);
extern Vec3 *func_1611B0(Body *body);
extern int func_11A1D8(float *distance, Vec3 *hit, Vec3 *normal, Vec3 *surface, Vec3 *center,
                       void *mesh, float radius, int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, float s, const Vec3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static inline void Accumulate(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, float s)
{
    out->x += a->x * s;
    out->y += a->y * s;
    out->z += a->z * s;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec3 *v)
{
    float length_sq = Dot(v, v);
    float inverse;

    if (length_sq < 2.3841857910156e-07f)
        return;
    inverse = 1.0f / Sqrt(length_sq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

void func_036C10(Object *object)
{
    Pair *pair;
    Vec3 *first;
    Vec3 *second;
    Vec3 center;
    Vec3 normal;
    Vec3 hit;
    Vec3 surface;
    Vec3 sum;
    Vec3 push;
    Vec3 delta;
    float distance;
    float radius = 0.5f;

    pair = object->pair;
    first = func_1611B0(pair->first);
    second = func_1611B0(pair->second);
    Add(&sum, first, second);
    center.x = sum.x * 0.5f;
    center.y = sum.y * 0.5f;
    center.z = sum.z * 0.5f;
    if (func_11A1D8(&distance, &hit, &normal, &surface, &center, D_0021BD5C, radius, 0)) {
        Copy(&push, &D_0022CDF8);
        if (0.9f <= normal.y && distance <= 0.18f) {
            push.x = 0;
            push.z = 0;
            push.y = hit.y - center.y + 0.18f;
        } else if (normal.y < 0.9f) {
            float length_sq;

            Sub(&delta, &hit, &center);
            length_sq = Dot(&delta, &delta);
            if (1.0000001111620804e-06f < length_sq) {
                if (Dot(&delta, &normal) < 0.0f) {
                    Scale(&push, 1.0f - radius / Sqrt(length_sq), &delta);
                } else {
                    Copy(&push, &delta);
                    Normalize(&delta);
                    AddScaled(&push, &delta, radius);
                }
            } else {
                Scale(&push, radius, &normal);
            }
        }
        Accumulate(&pair->first->position, &push);
        Accumulate(&pair->second->position, &push);
    }
}
