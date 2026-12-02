/* USA LEVEL_16.REL:0x074C20, 844-byte bounds builder.
 * Pinned GNU EE links 852 bytes with 208 different words from +0x0.
 * sqrtf is named but its fallback call is 16 bytes later in the trial.
 * Reopen with evidence for the accumulator layout and list helper ABI.
 * The 20 bytes after the return delay slot stay outside this body.
 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Shape {
    int kind;
    struct Vec3 vector;
    char fields10[0x18];
};

struct ShapeList {
    unsigned char count;
    char pad01[3];
    struct Shape *shapes;
};

struct BoxShape {
    char pad00[0x34];
    struct Vec3 minimum;
    struct Vec3 maximum;
};

struct Entry {
    char pad00[0xc];
    struct ShapeList *first;
    struct ShapeList *second;
    struct BoxShape *box;
    char pad18[0x34 - 0x18];
};

struct Table {
    char pad00[4];
    struct Entry *entries;
};

struct Object {
    struct Vec3 scale;
    char pad0c[0x40 - 0xc];
    struct Table *table;
    unsigned char index;
};

extern float sqrtf(float);
extern void func_073BC0(struct Vec3 *, struct Vec3 *, struct Shape *);
extern void func_073AF0(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                       const struct Vec3 *);
extern void func_0FB5C8(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                       const struct Vec3 *, const struct Vec3 *, const struct Vec3 *);

static inline void list_bounds(struct Vec3 *low, struct Vec3 *high,
                               const struct ShapeList *list)
{
    struct Shape *shape = list->shapes;
    struct Shape *end = shape + list->count;
    struct Vec3 next_low;
    struct Vec3 next_high;

    if (shape != end) {
        func_073BC0(low, high, shape++);
        while (shape != end) {
            func_073BC0(&next_low, &next_high, shape++);
            func_0FB5C8(low, high, low, high, &next_low, &next_high);
        }
    }
}

int func_074C20(struct Vec3 *low, struct Vec3 *high, struct Object *object)
{
    struct Vec3 minimums[4];
    struct Vec3 maximums[4];
    struct Entry *entry;
    struct ShapeList *first;
    struct ShapeList *second;
    struct BoxShape *box;
    struct Vec3 center;
    struct Vec3 half;
    unsigned int count = 0;
    unsigned int i;
    float scale;

    if (object->table == 0)
        return 0;
    entry = (struct Entry *)((unsigned int)object->table->entries
                            + object->index * sizeof(*entry));
    if (entry == 0)
        return 0;

    first = entry->first;
    second = entry->second;
    box = entry->box;
    if (first && first->count) {
        list_bounds(&minimums[count], &maximums[count], first);
        ++count;
    }
    if (second && second->count) {
        list_bounds(&minimums[count], &maximums[count], second);
        ++count;
    }
    if (box) {
        center.x = (box->minimum.x + box->maximum.x) * 0.5f;
        center.y = (box->minimum.y + box->maximum.y) * 0.5f;
        center.z = (box->minimum.z + box->maximum.z) * 0.5f;
        half.x = center.x - box->minimum.x;
        half.y = center.y - box->minimum.y;
        half.z = center.z - box->minimum.z;
        func_073AF0(&minimums[count], &maximums[count], &center, &half);
        ++count;
    }
    if (count == 0)
        return 0;

    low->x = minimums[0].x;
    low->y = minimums[0].y;
    low->z = minimums[0].z;
    high->x = maximums[0].x;
    high->y = maximums[0].y;
    high->z = maximums[0].z;
    for (i = 1; i != count; ++i)
        func_0FB5C8(low, high, low, high, &minimums[i], &maximums[i]);

    scale = sqrtf(object->scale.x * object->scale.x
                + object->scale.y * object->scale.y
                + object->scale.z * object->scale.z);
    low->x *= scale;
    low->y *= scale;
    low->z *= scale;
    high->x *= scale;
    high->y *= scale;
    high->z *= scale;
    return 1;
}
