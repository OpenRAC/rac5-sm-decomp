/* RAC5 role
 * Symbol: func_186320
 * Name: DrawGrindrailGateBeam
 * Kind: inferred
 * Subsystem: Level objects / Grind-rail gate
 * Confidence: medium
 * Behavior: Draw callback of a gate object. It does nothing while the
 *   opening value at 0x14 of the state is 0 or when the object's bounding
 *   sphere, scaled by the length of its forward row, lies outside one of the
 *   five view planes. Otherwise it builds a transform from the object's rows
 *   in a different order and a local offset, and has func_1E0068 draw the two
 *   groups of parts.
 * Evidence: The update callback of the class GrindrailGate at
 *   LEVEL_03:0x1794D8 appends the object and this function to the draw list.
 *   func_128E80 transforms a point by the object's matrix, and func_1E0068
 *   loops over the two part arrays described by D_0021C288. What the parts
 *   look like is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x186320; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x186320 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 normal;
    float distance;
} Plane;

typedef struct {
    char pad00[0x60];
    Plane planes[5];
} Camera;

typedef struct {
    char pad00[0x38];
    float radius;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[0x2C];
} Variant;

typedef struct {
    char pad00[4];
    Variant *variants;
} ObjectClass;

typedef struct {
    char pad00[0x14];
} BeamPart;

typedef struct {
    char pad00[0x10];
} GlowPart;

typedef struct {
    char pad00[0x14];
    float strength;
    char pad18[4];
    float phase;
    char pad20[0xC];
    Vec3 offset;
    BeamPart parts[2];
    GlowPart glow[1];
} BeamState;

typedef struct {
    Vec4 rows[3];
    Vec4 position;
    ObjectClass *object_class;
    unsigned char variant;
    char pad45[0x13];
    BeamState *state;
} Object;

typedef struct {
    Vec3 rows[3];
    Vec3 position;
} Transform;

typedef struct BeamTable BeamTable;

extern Camera *D_0020A440;
extern BeamTable D_0021C288;
extern Vec3 D_00237568;

extern float sqrtf(float value);
extern void func_128E80(Vec3 *out, Object *matrix, Vec3 *point);
extern void func_1E0068(BeamPart *parts, GlowPart *glow, Transform *transform, BeamTable *table, Vec3 *offset, float strength, float phase);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ unsigned char IsVisible(const Plane *planes, int count, const Vec3 *position, float radius)
{
    const Plane *plane = planes;
    const Plane *end = planes + count;

    do {
        if (Dot(position, &plane->normal) + plane->distance < -radius)
            return 0;
        plane++;
    } while (plane != end);
    return 1;
}

void func_186320(Object *object)
{
    BeamState *state = object->state;
    ObjectClass *object_class = object->object_class;
    Transform transform;
    float scale;
    Variant *variant;

    if (state->strength == 0.0f)
        return;
    scale = Length((Vec3 *)&object->rows[2]);
    variant = &object_class->variants[object->variant];
    if (IsVisible(D_0020A440->planes, 5, (Vec3 *)&object->position, scale * variant->model->radius)) {
        transform.rows[0] = *(Vec3 *)&object->rows[1];
        transform.rows[1] = *(Vec3 *)&object->rows[2];
        transform.rows[2] = *(Vec3 *)&object->rows[0];
        func_128E80(&transform.position, object, &D_00237568);
        func_1E0068(state->parts, state->glow, &transform, &D_0021C288, &state->offset, state->strength, state->phase);
    }
}
