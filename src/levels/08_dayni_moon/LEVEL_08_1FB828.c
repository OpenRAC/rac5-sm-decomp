/* RAC5 role
 * Symbol: func_1FB828
 * Name: PushOutOfHexagon
 * Kind: descriptive
 * Subsystem: Collision / Shape test
 * Confidence: medium
 * Behavior: Tests a round object against a hexagonal area centered on
 *   another object. It first checks the flat pair of sides along Z, then four
 *   table sides, each widened by the radius. For a single crossed side it
 *   stores that side's direction and the depth; when a second side is crossed
 *   it blends both directions by depth and normalizes the result. It returns 1
 *   when a side was crossed, else 0.
 * Evidence: The factor 0.8660254 and the four entries of D_00277AB8, each a
 *   direction and a corner, give the six sides. The caller adds the direction
 *   times the depth to the object's position.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1FB828; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1FB828 */
typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad_00[0x60];
    float size;
} Config;

typedef struct {
    char pad_00[0x30];
    float x;
    float y;
    float z;
    char pad_3C[0x54 - 0x3C];
    Config *config;
} Object;

typedef struct {
    char pad_00[0x14];
    float radius;
} Point;

typedef struct {
    Vec2 normal;
    Vec2 corner;
} Side;

extern Side D_00277AB8[4];
extern float sqrtf(float x);

static __inline__ void Set(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void Sub(Vec2 *out, const Vec2 *a, const Vec2 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec2 *out, const Vec2 *v, float s)
{
    out->x = v->x * s;
    out->z = v->z * s;
}

static __inline__ void AddScaled(Vec2 *out, const Vec2 *v, float s)
{
    out->x += v->x * s;
    out->z += v->z * s;
}

static __inline__ float Dot(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float SetLength(Vec2 *v, float size)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = size / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

int func_1FB828(Object *area, float *depth, Vec2 *push, Object *o, Point *point)
{
    Vec2 delta;
    Vec2 corner;
    Vec2 offset;
    float limit;
    float size;
    float distance;
    unsigned int i;
    int hit;

    hit = 0;
    size = area->config->size;
    Set(&delta, o->x - area->x, o->z - area->z);
    limit = size * 0.8660254f - point->radius;
    if (limit < __builtin_fabsf(delta.z)) {
        push->x = 0.0f;
        push->z = 0.0f < delta.z ? -1.0f : 1.0f;
        *depth = __builtin_fabsf(delta.z) - limit;
        hit = 1;
    }
    for (i = 0; i < 4; i++) {
        Side *side = &D_00277AB8[i];

        Set(&corner, size * side->corner.x + side->normal.x * point->radius,
            size * side->corner.z + side->normal.z * point->radius);
        Sub(&offset, &delta, &corner);
        distance = Dot(&offset, &side->normal);
        if (distance < 0.0f) {
            if (hit) {
                Scale(push, push, *depth);
                AddScaled(push, &side->normal, -distance);
                *depth = SetLength(push, 1.0f);
                return 1;
            }
            hit = 1;
            push->x = side->normal.x;
            push->z = side->normal.z;
            *depth = -distance;
        }
    }
    return hit;
}
