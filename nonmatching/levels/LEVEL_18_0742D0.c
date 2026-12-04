/* LEVEL_18.REL:0x0742D0, 844-byte body.
 * Combines the alternate shape lists and point extents before scaling both output vectors.
 * pinned links 860 bytes with 210 differing words,
 * beginning at +0x0. The named import sites also differ.
 * Recover the aggregate and scratch alignment and reconcile the accepted no-argument caller with the three-argument body.
 */
struct Vec3 {
    float x, y, z;
};

struct Shape {
    char bytes[0x28];
};

struct Shapes {
    unsigned char count;
    struct Shape *first;
};

struct Points {
    char pad00[0x34];
    struct Vec3 start;
    struct Vec3 end;
};

struct BoundsModel {
    char pad00[0xc];
    struct Shapes *first;
    struct Shapes *second;
    struct Points *points;
    char pad18[0x1c];
};

struct BoundsTable {
    char pad00[4];
    struct BoundsModel *models;
};

struct Object {
    struct Vec3 scale;
    char pad0c[0x34];
    struct BoundsTable *table;
    unsigned char index;
};

extern void func_073270(struct Vec3 *, struct Vec3 *, struct Shape *);
extern void func_0731A0(struct Vec3 *, struct Vec3 *, const float *, const float *);
extern void func_0F9E00(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                       const struct Vec3 *, const struct Vec3 *, const struct Vec3 *);
extern float sqrtf(float);

static __inline__ void group_bounds(struct Vec3 *lo, struct Vec3 *hi, struct Shapes *group,
                                    struct Vec3 *next_lo, struct Vec3 *next_hi)
{
    struct Shape *shape = group->first;
    struct Shape *end = shape + group->count;

    if (shape != end) {
        func_073270(lo, hi, shape++);
        while (shape != end) {
            func_073270(next_lo, next_hi, shape++);
            func_0F9E00(lo, hi, lo, hi, next_lo, next_hi);
        }
    }
}

int func_0742D0(struct Vec3 *lo, struct Vec3 *hi, const struct Object *object)
{
    struct BoundsModel *model;
    struct Vec3 low[4], high[4];
    struct Vec3 next_lo, next_hi;
    unsigned int count = 0;
    unsigned int i;
    float scale;

    if (object->table == 0)
        return 0;
    model = (struct BoundsModel *)((unsigned int)object->table->models +
                                  object->index * sizeof(*model));
    if (model == 0)
        return 0;

    if (model->first != 0 && model->first->count != 0) {
        group_bounds(&low[count], &high[count], model->first, &next_lo, &next_hi);
        count++;
    }
    if (model->second != 0 && model->second->count != 0) {
        group_bounds(&low[count], &high[count], model->second, &next_lo, &next_hi);
        count++;
    }
    if (model->points != 0) {
        struct Points *points = model->points;

        next_lo.x = (points->start.x + points->end.x) * 0.5f;
        next_lo.y = (points->start.y + points->end.y) * 0.5f;
        next_lo.z = (points->start.z + points->end.z) * 0.5f;
        next_hi.x = next_lo.x - points->start.x;
        next_hi.y = next_lo.y - points->start.y;
        next_hi.z = next_lo.z - points->start.z;
        func_0731A0(&low[count], &high[count], &next_lo.x, &next_hi.x);
        count++;
    }

    if (count == 0)
        return 0;
    *lo = low[0];
    *hi = high[0];
    for (i = 1; i < count; i++)
        func_0F9E00(lo, hi, lo, hi, &low[i], &high[i]);

    scale = sqrtf(object->scale.x * object->scale.x +
                  object->scale.y * object->scale.y +
                  object->scale.z * object->scale.z);
    lo->x *= scale;
    lo->y *= scale;
    lo->z *= scale;
    hi->x *= scale;
    hi->y *= scale;
    hi->z *= scale;
    return 1;
}
