/* RAC5 role
 * Symbol: func_066630
 * Name: GetCollisionRadius
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: high
 * Behavior: Returns the radius of a sphere around the origin that contains
 *   the collision data of a part. For every shape of its two groups it adds
 *   the distance of the center to the size of the shape: one radius for type
 *   0, radius plus half length for type 4, the length of the half extents for
 *   type 5. The box of the part counts with the distance of its center plus
 *   half its diagonal. The largest value is returned, or zero when the part
 *   has no data.
 * Evidence: The caller stores the result in a float field of an object. Each
 *   group holds a count byte and an array of 0x28 byte records whose first
 *   word selects the measurement; the box has two corners at 0x34 and 0x40.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x066630, LEVEL_21.REL + 0x066630; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x066630 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Shape {
    int type_00;
    Vec3 center_04;
    float pad_10;
    Vec3 size_14;
    char pad_20[8];
} Shape;

typedef struct Group {
    unsigned char count_00;
    char pad_01[3];
    Shape *shapes_04;
} Group;

typedef struct Box {
    char pad_00[0x34];
    Vec3 low_34;
    Vec3 high_40;
} Box;

typedef struct Part {
    char pad_00[0xC];
    Group *first_0C;
    Group *second_10;
    Box *box_14;
} Part;

extern float sqrtf(float x);

static inline const float *Max(const float *a, const float *b)
{
    if (*b < *a)
        return a;
    return b;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline float ShapeRadius(const Shape *shape)
{
    switch (shape->type_00) {
    case 5:
        return Length(&shape->center_04) + Length(&shape->size_14);
    case 0:
        return Length(&shape->center_04) + shape->size_14.x;
    case 4:
        return Length(&shape->center_04) + shape->size_14.x + shape->size_14.y;
    }
    return 0.0f;
}

static inline float ShapesRadius(const Shape *shapes, int count)
{
    const Shape *shape = shapes;
    const Shape *end = shapes + count;
    float radius;
    float next;
    float value;

    if (shape != end) {
        radius = ShapeRadius(shape);
        for (shape = shapes + 1; shape != end; shape++) {
            value = ShapeRadius(shape);
            next = value;
            radius = *Max(&radius, &next);
        }
        return radius;
    }
    return 0.0f;
}

static inline float BoxRadius(const Box *box)
{
    const Vec3 *low = &box->low_34;
    const Vec3 *high = &box->high_40;
    Vec3 center;
    Vec3 half;
    float x = low->x + high->x;
    float y = low->y + high->y;
    float z = low->z + high->z;

    x = x * 0.5f;
    y = y * 0.5f;
    z = z * 0.5f;
    center.x = x;
    center.y = y;
    center.z = z;
    half.x = center.x - low->x;
    half.y = center.y - low->y;
    half.z = center.z - low->z;
    return Length(&center) + Length(&half);
}

float func_066630(const Part *part)
{
    const Group *first = part->first_0C;
    const Group *second = part->second_10;
    const Box *box = part->box_14;
    float radius = 0.0f;
    float next;
    float extent;
    float value;

    if (first != 0 && first->count_00 != 0)
        radius = ShapesRadius(first->shapes_04, first->count_00);
    if (second != 0 && second->count_00 != 0) {
        value = ShapesRadius(second->shapes_04, second->count_00);
        next = value;
        radius = *Max(&radius, &next);
    }
    if (box != 0) {
        extent = BoxRadius(box);
        radius = *Max(&radius, &extent);
    }
    return radius;
}
