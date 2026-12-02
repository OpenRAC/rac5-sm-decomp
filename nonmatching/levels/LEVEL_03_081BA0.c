/* LEVEL_03.REL 0x081BA0. Isolated pinned link gives 860/844 bytes and 209
 * differing words from +0x0. Collects and merges two shape groups and an
 * optional bounds record, then scales both outputs. Reconcile the integer
 * result and live arguments in the accepted callers and recover the
 * separate group loop lifetimes.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int type_00;
    Vec3 v_04;
    char pad_10[4];
    float f_14;
    float f_18;
} Shape;

struct ShapeEntry {
    Shape shape;
    char trailing[0x28 - sizeof(Shape)];
};

struct ShapeGroup {
    unsigned char count;
    struct ShapeEntry *entries;
};

struct ExtraBounds {
    char prefix[0x34];
    Vec3 lo;
    Vec3 hi;
};

struct ModelBounds {
    char prefix[0x0c];
    struct ShapeGroup *first;
    struct ShapeGroup *second;
    struct ExtraBounds *extra;
    char suffix[0x34 - 0x18];
};

struct ModelTable {
    char prefix[4];
    struct ModelBounds *bounds;
};

struct Src0133E8 {
    float axis[3];
    char prefix[0x40 - 0x0c];
    struct ModelTable *models;
    unsigned char index;
};

extern void func_080C70(Vec3 *, Vec3 *, Shape *);
extern void func_080BB0(float *, float *, const float *, const float *);
extern void func_1191C8(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *,
                        const Vec3 *, const Vec3 *);
extern float sqrtf(float);

static __inline__ void group_bounds(struct ShapeGroup *group, Vec3 *lo, Vec3 *hi)
{
    struct ShapeEntry *entry = group->entries;
    struct ShapeEntry *end = entry + group->count;
    Vec3 entry_lo;
    Vec3 entry_hi;

    if (entry != end)
        func_080C70(lo, hi, &entry++->shape);
    while (entry != end) {
        func_080C70(&entry_lo, &entry_hi, &entry++->shape);
        func_1191C8(lo, hi, lo, hi, &entry_lo, &entry_hi);
    }
}

int func_081BA0(float *lo, float *hi, struct Src0133E8 *object)
{
    Vec3 lows[4];
    Vec3 highs[4];
    struct ModelBounds *model;
    unsigned int count = 0;
    unsigned int i;
    float scale;

    if (object->models == 0)
        return 0;
    model = object->models->bounds + object->index;
    if (model == 0)
        return 0;

    if (model->first != 0 && model->first->count != 0) {
        group_bounds(model->first, &lows[count], &highs[count]);
        ++count;
    }
    if (model->second != 0 && model->second->count != 0) {
        group_bounds(model->second, &lows[count], &highs[count]);
        ++count;
    }
    if (model->extra != 0) {
        struct ExtraBounds *box = model->extra;
        Vec3 center;
        Vec3 half;

        center.x = (box->lo.x + box->hi.x) * 0.5f;
        center.y = (box->lo.y + box->hi.y) * 0.5f;
        center.z = (box->lo.z + box->hi.z) * 0.5f;
        half.x = center.x - box->lo.x;
        half.y = center.y - box->lo.y;
        half.z = center.z - box->lo.z;
        func_080BB0(&lows[count].x, &highs[count].x, &center.x, &half.x);
        ++count;
    }
    if (count == 0)
        return 0;

    lo[0] = lows[0].x;
    lo[1] = lows[0].y;
    lo[2] = lows[0].z;
    hi[0] = highs[0].x;
    hi[1] = highs[0].y;
    hi[2] = highs[0].z;
    for (i = 1; i < count; ++i)
        func_1191C8((Vec3 *)lo, (Vec3 *)hi, (Vec3 *)lo, (Vec3 *)hi,
                    &lows[i], &highs[i]);

    scale = sqrtf(object->axis[0] * object->axis[0] +
                  object->axis[1] * object->axis[1] +
                  object->axis[2] * object->axis[2]);
    lo[0] *= scale;
    lo[1] *= scale;
    lo[2] *= scale;
    hi[0] *= scale;
    hi[1] *= scale;
    hi[2] *= scale;
    return 1;
}
