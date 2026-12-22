/* RAC5 role
 * Symbol: func_15E060
 * Name: CollectSlotObjectsHitByRay
 * Kind: descriptive
 * Subsystem: Collision / Ray query
 * Confidence: high
 * Behavior: Builds the normalized direction and the length of the line from
 *   the first point to the second, or uses the fixed direction D_00206D08 and
 *   length 0 when the points almost coincide. It then tests the twelve slots
 *   of the group, skips empty ones and the given actor, stores every actor
 *   whose shape list is hit in the result array and returns how many were
 *   stored.
 * Evidence: func_01E988 is the shape-list ray test. The sibling
 *   LEVEL_06_15DEA0 runs the same steps and returns the first actor hit, and
 *   the caller LEVEL_06_1870E0 uses the returned number as the length of the
 *   result array.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x15E060; one complete USA placement
 */

/* LEVEL_06.REL:0x15E060 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int type;
    float parameters[9];
} Shape;

typedef struct {
    unsigned char count;
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x10];
    ShapeList *list;
    char pad14[0x20];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
} Model;

typedef struct {
    float matrix[16];
    Model *model;
    unsigned char part;
} Actor;

typedef struct {
    Actor *actor;
    char pad04[0x18];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Group;

extern const Vec3 D_00206D08;

extern float sqrtf(float x);
extern int func_01E988(const Vec3 *start, const Vec3 *direction, float length, Shape *shapes, int count, float *matrix);

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Normalize(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = Dot(v, v);
    float length;
    float scale;

    if (squared < 2.3841858e-07f) {
        Copy(out, fallback);
        return 0.0f;
    }
    length = Sqrt(squared);
    scale = 1.0f / length;
    Scale(out, scale, v);
    return length;
}

unsigned int func_15E060(Actor **results, Group *group, Actor *ignored, const Vec3 *start, const Vec3 *end)
{
    Vec3 delta;
    Vec3 direction;
    float length;
    unsigned int count = 0;
    int i;

    Subtract(&delta, end, start);
    length = Normalize(&direction, &delta, &D_00206D08);
    for (i = 0; i < 12; i++) {
        Slot *slot = &group->slots[i];
        Actor *actor = slot->actor;
        ShapeList *list;

        if (actor == 0 || actor == ignored)
            continue;
        list = actor->model->parts[actor->part].list;
        if ((unsigned char)func_01E988(start, &direction, length, list->shapes, list->count, actor->matrix))
            results[count++] = actor;
    }
    return count;
}
