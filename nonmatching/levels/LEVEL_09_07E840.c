/* LEVEL_09.REL 0x07E840..0x07EB8C (exclusive).
 * 896/844 linked bytes, first differing byte +0x4.
 * Review the lifetimes of the two temporary bound pairs and the bank count.
 */
struct Vec3 {
    float x, y, z;
};

struct Shape {
    int type;
    struct Vec3 axis;
    char reserved[0x28 - 0x10];
};

struct ShapeList {
    unsigned char count;
    struct Shape *first;
};

struct Bounds {
    char leading[0x34];
    struct Vec3 lower;
    struct Vec3 upper;
};

struct ShapeBank {
    char leading[0x0c];
    struct ShapeList *primary;
    struct ShapeList *secondary;
    struct Bounds *bounds;
    char trailing[0x34 - 0x18];
};

struct ShapeTable {
    char leading[4];
    struct ShapeBank *banks;
};

struct Object {
    struct Vec3 scale;
    char leading[0x40 - 0x0c];
    struct ShapeTable *table;
    unsigned char bank;
};

extern void func_07D910(struct Vec3 *, struct Vec3 *, struct Shape *);
extern void func_07D850(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                         const struct Vec3 *);
extern void func_114448(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                  const struct Vec3 *, const struct Vec3 *, const struct Vec3 *);
extern float sqrtf(float);

int func_07E840(struct Vec3 *lower, struct Vec3 *upper, struct Object *obj)
{
    struct ShapeBank *bank;
    struct ShapeList *list;
    struct ShapeList *secondary;
    struct Bounds *bounds;
    struct Vec3 lo[3];
    struct Vec3 hi[3];
    struct Vec3 center;
    struct Vec3 radius;
    int count = 0;
    int i;
    float scale;

    if (obj->table == 0)
        return 0;
    bank = (struct ShapeBank *)((unsigned int)obj->table->banks
                              + obj->bank * sizeof(*bank));
    if (bank == 0)
        return 0;
    list = bank->primary;
    secondary = bank->secondary;
    bounds = bank->bounds;
    if (list != 0 && list->count != 0) {
        struct Shape *shape = list->first;
        struct Shape *end = shape + list->count;
        if (shape != end) {
            func_07D910(&lo[0], &hi[0], shape++);
            while (shape != end) {
                func_07D910(&center, &radius, shape++);
                func_114448(&lo[0], &hi[0], &lo[0], &hi[0], &center, &radius);
            }
        }
        count = 1;
    }
    if (secondary != 0 && secondary->count != 0) {
        struct Shape *shape = secondary->first;
        struct Shape *end = shape + secondary->count;
        struct Vec3 *lo_next = &lo[count];
        struct Vec3 *hi_next = &hi[count];
        ++count;
        if (shape != end) {
            func_07D910(lo_next, hi_next, shape++);
            while (shape != end) {
                func_07D910(&center, &radius, shape++);
                func_114448(lo_next, hi_next, lo_next, hi_next, &center, &radius);
            }
        }
    }
    if (bounds != 0) {
        center.x = (bounds->lower.x + bounds->upper.x) * 0.5f;
        center.y = (bounds->lower.y + bounds->upper.y) * 0.5f;
        center.z = (bounds->lower.z + bounds->upper.z) * 0.5f;
        radius.x = center.x - bounds->lower.x;
        radius.y = center.y - bounds->lower.y;
        radius.z = center.z - bounds->lower.z;
        func_07D850(&lo[count], &hi[count], &center, &radius);
        ++count;
    }
    if (count == 0)
        return 0;

    lower->x = lo[0].x;
    lower->y = lo[0].y;
    lower->z = lo[0].z;
    upper->x = hi[0].x;
    upper->y = hi[0].y;
    upper->z = hi[0].z;
    for (i = 1; i != count; ++i)
        func_114448(lower, upper, lower, upper, &lo[i], &hi[i]);

    scale = sqrtf(obj->scale.x * obj->scale.x + obj->scale.y * obj->scale.y
                  + obj->scale.z * obj->scale.z);
    lower->x *= scale;
    lower->y *= scale;
    lower->z *= scale;
    upper->x *= scale;
    upper->y *= scale;
    upper->z *= scale;
    return 1;
}
