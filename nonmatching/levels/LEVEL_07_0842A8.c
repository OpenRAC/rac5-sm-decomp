/* LEVEL_07.REL:0x0842A8.
 * Combines bounds for two shape groups and an optional endpoint pair with the cylindrical bounds helpers.
 * pinned / gnu-ee-trial links 860 of 844 bytes.
 * 209 differing words, first at +0x0.
 * Reopen by reviewing the following condition.
 * Recover the loop lifetimes and compare the cylinder-specific shape call roles in other modules.
 */
extern float sqrtf(float);

struct Shape {
    int kind;
    float position[3];
    char pad10[4];
    float radius;
    float extra;
};

struct ShapeSlot {
    struct Shape shape;
    char pad1C[0x28 - 0x1C];
};

struct ShapeList {
    unsigned char count;
    struct ShapeSlot *entries;
};

struct Endpoints {
    char pad00[0x34];
    float first[3];
    float second[3];
};

struct ShapeRecord {
    char pad00[0xC];
    const struct ShapeList *groups[2];
    struct Endpoints *endpoints;
    char pad18[0x34 - 0x18];
};

struct ShapeTable {
    char pad00[4];
    struct ShapeRecord *records;
};

struct Actor {
    float scale[3];
    char pad0C[0x40 - 0xC];
    const struct ShapeTable *shape_table;
    unsigned char shape_index;
};

extern void func_083248(float *, float *, struct Shape *);
extern void func_083178(float *, float *, float *, float *);
extern void func_11E0A8(float *, float *,
                         const float *, const float *, const float *, const float *);

static __inline__ void list_bounds(float *lower, float *upper,
                                    const struct ShapeList *list)
{
    struct ShapeSlot *shape = list->entries;
    struct ShapeSlot *end = shape + list->count;
    float next_lower[3], next_upper[3];

    if (shape == end)
        return;
    func_083248(lower, upper, &shape++->shape);
    while (shape != end) {
        func_083248(next_lower, next_upper, &shape++->shape);
        func_11E0A8(lower, upper, lower, upper, next_lower, next_upper);
    }
}

int func_0842A8(float *lower, float *upper, struct Actor *actor)
{
    const struct ShapeRecord *record;
    struct Endpoints *ends;
    float minima[4][3];
    float maxima[4][3];
    unsigned int used = 0;
    unsigned int i;
    float scale;

    if (!actor->shape_table)
        return 0;
    record = (const struct ShapeRecord *)((unsigned int)actor->shape_table->records
                                          + actor->shape_index * sizeof(*record));
    if (!record)
        return 0;

    if (record->groups[0] && record->groups[0]->count) {
        list_bounds(minima[used], maxima[used], record->groups[0]);
        ++used;
    }
    if (record->groups[1] && record->groups[1]->count) {
        list_bounds(minima[used], maxima[used], record->groups[1]);
        ++used;
    }
    ends = record->endpoints;
    if (ends) {
        float midpoint[3], axis[3];

        midpoint[0] = (ends->first[0] + ends->second[0]) * 0.5f;
        midpoint[1] = (ends->first[1] + ends->second[1]) * 0.5f;
        midpoint[2] = (ends->first[2] + ends->second[2]) * 0.5f;
        axis[0] = midpoint[0] - ends->first[0];
        axis[1] = midpoint[1] - ends->first[1];
        axis[2] = midpoint[2] - ends->first[2];
        func_083178(minima[used], maxima[used], midpoint, axis);
        ++used;
    }
    if (!used)
        return 0;

    lower[0] = minima[0][0];
    lower[1] = minima[0][1];
    lower[2] = minima[0][2];
    upper[0] = maxima[0][0];
    upper[1] = maxima[0][1];
    upper[2] = maxima[0][2];
    for (i = 1; i < used; ++i)
        func_11E0A8(lower, upper, lower, upper, minima[i], maxima[i]);

    scale = sqrtf(actor->scale[0] * actor->scale[0] +
                  actor->scale[1] * actor->scale[1] +
                  actor->scale[2] * actor->scale[2]);
    lower[0] *= scale;
    lower[1] *= scale;
    lower[2] *= scale;
    upper[0] *= scale;
    upper[1] *= scale;
    upper[2] *= scale;
    return 1;
}
