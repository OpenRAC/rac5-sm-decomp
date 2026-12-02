/*
 * pinned links 872/844 bytes, 213 different words, first byte +0x0.
 * Recover the original first-item and loop-pointer lifetimes and verify
 * scale generation against its named sqrtf site.
 */
/* Combine bounds from both shape lists and the optional box, then scale them. */
struct Vec3 {
    float xyz[3];
};

struct Shape {
    int kind;
    struct Vec3 position;
    char data[0x18];
};

struct ShapeList {
    unsigned char count;
    char pad01[3];
    struct Shape *items;
};

struct BoxShape {
    char pad00[0x34];
    struct Vec3 low;
    struct Vec3 high;
};

struct ModelBounds {
    char pad00[0x0c];
    struct ShapeList *first;
    struct ShapeList *second;
    struct BoxShape *box;
    char pad18[0x1c];
};

struct ModelTable {
    char pad00[4];
    struct ModelBounds *entries;
};

struct Actor {
    struct Vec3 basis;
    char pad0c[0x34];
    const struct ModelTable *table;
    unsigned char index;
};

extern float sqrtf(float);
extern void func_073AE8(struct Vec3 *, struct Vec3 *, struct Shape *);
extern void func_073A28(float *, float *, const float *, const float *);
extern void func_0FB6E8(struct Vec3 *, struct Vec3 *, const struct Vec3 *,
                        const struct Vec3 *, const struct Vec3 *, const struct Vec3 *);

static __inline__ void accumulate(struct Vec3 *low, struct Vec3 *high,
                                  const struct ShapeList *list)
{
    struct Shape *shape = list->items;
    struct Shape *end = shape + list->count;
    struct Vec3 item_low, item_high;

    if (shape != end) {
        func_073AE8(low, high, shape++);
        while (shape != end) {
            func_073AE8(&item_low, &item_high, shape++);
            func_0FB6E8(low, high, low, high, &item_low, &item_high);
        }
    }
}

int func_074A18(struct Vec3 *low, struct Vec3 *high, const struct Actor *actor)
{
    struct Vec3 lows[4], highs[4];
    struct Vec3 center, half;
    const struct ModelBounds *bounds;
    unsigned int count = 0;
    unsigned int i;
    float scale;

    if (actor->table == 0)
        return 0;
    bounds = &actor->table->entries[actor->index];
    if (bounds == 0)
        return 0;
    if (bounds->first != 0 && bounds->first->count != 0) {
        accumulate(&lows[count], &highs[count], bounds->first);
        ++count;
    }
    if (bounds->second != 0 && bounds->second->count != 0) {
        accumulate(&lows[count], &highs[count], bounds->second);
        ++count;
    }
    if (bounds->box != 0) {
        const struct BoxShape *box = bounds->box;
        for (i = 0; i < 3; ++i) {
            center.xyz[i] = 0.5f * (box->low.xyz[i] + box->high.xyz[i]);
            half.xyz[i] = center.xyz[i] - box->low.xyz[i];
        }
        func_073A28(lows[count].xyz, highs[count].xyz, center.xyz, half.xyz);
        ++count;
    }
    if (count == 0)
        return 0;

    *low = lows[0];
    *high = highs[0];
    for (i = 1; i < count; ++i)
        func_0FB6E8(low, high, low, high, &lows[i], &highs[i]);

    scale = sqrtf(actor->basis.xyz[0] * actor->basis.xyz[0] +
                  actor->basis.xyz[1] * actor->basis.xyz[1] +
                  actor->basis.xyz[2] * actor->basis.xyz[2]);
    for (i = 0; i < 3; ++i)
        low->xyz[i] *= scale;
    for (i = 0; i < 3; ++i)
        high->xyz[i] *= scale;
    return 1;
}
