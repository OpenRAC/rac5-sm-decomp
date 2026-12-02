/* USA LEVEL_17.REL:0x075000.
 * Pinned -O2 -G0 SN link: 860/844 bytes, 210 differing words. First byte
 * differs at +0x4.
 * This uses the full three-axis extent helpers. Recover the original first-
 * list and second-list loop scopes and the stack layout before retrying.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int type;
    Vec3 position;
    char pad_10[4];
    float radius, extra_radius;
    char pad_1c[0xc];
} Shape;

typedef struct {
    unsigned char count;
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad_00[0x34];
    Vec3 lo, hi;
} Box;

typedef struct {
    char pad_00[0x0c];
    ShapeList *first, *second;
    Box *box;
    char pad_18[0x1c];
} CollisionModel;

typedef struct {
    char pad_00[4];
    CollisionModel *models;
} ModelTable;

typedef struct {
    Vec3 scale;
    char pad_0c[0x34];
    ModelTable *table;
    unsigned char model;
} ModelInstance;

extern void func_0740D0(Vec3 *lo, Vec3 *hi, Shape *shape);
extern void func_074010(float *lo, float *hi, const float *center, const float *extent);
extern void func_0FABD8(Vec3 *lo, Vec3 *hi, const Vec3 *lo1, const Vec3 *hi1,
                        const Vec3 *lo2, const Vec3 *hi2);
extern float sqrtf(float value);

static __inline__ void list_bounds(Vec3 *lo, Vec3 *hi, ShapeList *list)
{
    Shape *shape = list->shapes;
    Shape *end = shape + list->count;
    Vec3 shape_lo, shape_hi;

    if (shape != end) {
        func_0740D0(lo, hi, shape++);
        while (shape != end) {
            func_0740D0(&shape_lo, &shape_hi, shape++);
            func_0FABD8(lo, hi, lo, hi, &shape_lo, &shape_hi);
        }
    }
}

int func_075000(Vec3 *lo, Vec3 *hi, ModelInstance *instance)
{
    Vec3 lows[4], highs[4];
    CollisionModel *model;
    ShapeList *first, *second;
    Box *box;
    int count = 0;
    int i;
    float scale;

    if (instance->table == 0)
        return 0;
    model = (CollisionModel *)((unsigned int)instance->table->models
                             + instance->model * sizeof(*model));
    if (model == 0)
        return 0;

    first = model->first;
    second = model->second;
    box = model->box;
    if (first && first->count) {
        list_bounds(&lows[0], &highs[0], first);
        count = 1;
    }
    if (second && second->count) {
        list_bounds(&lows[count], &highs[count], second);
        ++count;
    }
    if (box) {
        Vec3 center, extent;

        center.x = (box->lo.x + box->hi.x) * 0.5f;
        center.y = (box->lo.y + box->hi.y) * 0.5f;
        center.z = (box->lo.z + box->hi.z) * 0.5f;
        extent.x = center.x - box->lo.x;
        extent.y = center.y - box->lo.y;
        extent.z = center.z - box->lo.z;
        func_074010(&lows[count].x, &highs[count].x, &center.x, &extent.x);
        ++count;
    }
    if (count == 0)
        return 0;

    lo->x = lows[0].x;
    lo->y = lows[0].y;
    lo->z = lows[0].z;
    hi->x = highs[0].x;
    hi->y = highs[0].y;
    hi->z = highs[0].z;
    for (i = 1; i < count; ++i)
        func_0FABD8(lo, hi, lo, hi, &lows[i], &highs[i]);

    scale = sqrtf(instance->scale.x * instance->scale.x
                  + instance->scale.y * instance->scale.y
                  + instance->scale.z * instance->scale.z);
    lo->x *= scale;
    lo->y *= scale;
    lo->z *= scale;
    hi->x *= scale;
    hi->y *= scale;
    hi->z *= scale;
    return 1;
}
