/*
 * USA LEVEL_01.REL:0x1CE388, pinned -O2 -G0.
 * 376/380 linked bytes, 75 differing words,
 * first difference at +0x44.
 * Reopen when evidence can trace nested collision outputs and establish the
 * ownership of the four nonzero tails.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct Matrix Matrix;
typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    int key;
} ObjectInfo;

struct Object {
    char pad00[0x40];
    ObjectInfo *info;
};

typedef struct {
    char pad00[0x1C];
    Vec3 local_origin;
    float range;
    char pad2C[0xC];
    int ignore_key;
} Config;

typedef struct {
    Vec3 normal;
    unsigned int flags;
    Object *object;
    int kind;
} Hit;

typedef union {
    struct {
        Vec3 vector;
        unsigned int flags;
        Object *object;
        int kind;
    } contact;
    struct {
        char pad00[0x10];
        Vec3 vector;
    } correction;
} ContactWork;

extern void func_125E78(Vec3 *out, const Matrix *matrix, const Vec3 *point);
extern int func_01FBA8(Vec3 *point, ContactWork *work, Vec3 *delta, Vec3 *adjustment,
                       float *distance, Hit *hit, const Vec3 *target,
                       unsigned int mask, void *ignore, int mode, float range);

int func_1CE388(Object *object, Vec3 *movement, Vec3 *work_vector, Vec3 *normal,
                const Matrix *matrix, const Config *config, Hit *result)
{
    Vec3 start;
    Vec3 target;
    Vec3 delta;
    float distance;
    ContactWork work;
    Hit hit;

    (void)object;
    (void)work_vector;
    if (result != 0) {
        result->kind = 0;
        result->object = 0;
    }

    func_125E78(&start, matrix, &config->local_origin);
    target.y = start.y + movement->y;
    target.z = start.z + movement->z;
    target.x = start.x + movement->x;

    if (func_01FBA8(&target, &work, &delta, &work.correction.vector,
                   &distance, &hit, &target, 0x828, 0, 0, config->range) == 0)
        return 0;

    movement->x += delta.x;
    movement->y += delta.y;
    movement->z += delta.z;
    if (hit.kind == 2 && hit.object->info->key == config->ignore_key)
        return 0;
    if (normal != 0) {
        normal->x = hit.normal.x;
        normal->z = hit.normal.z;
        normal->y = hit.normal.y;
    }
    if (result != 0)
        *result = hit;
    return 1;
}
