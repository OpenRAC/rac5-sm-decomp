/* LEVEL_10.REL:0x082420.
 * The pinned route links 900 of 844 bytes, with 221 differing words.
 * First differing word at +0x4.
 * Reopen after reviewing the stack bounds arrays, combined loop schedule and accepted caller declaration.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

struct BoundShape;

struct ShapeSlot {
    char bytes[0x28];
};

struct BoundList {
    unsigned char count;
    char pad01[3];
    struct ShapeSlot *shapes;
};

struct BoundPoints {
    char pad00[0x34];
    Vec3 first;
    Vec3 second;
};

struct BoundRecord {
    char pad00[0xc];
    struct BoundList *first;
    struct BoundList *second;
    struct BoundPoints *points;
    char pad18[0x1c];
};

struct BoundTable {
    char pad00[4];
    struct BoundRecord *records;
};

struct BoundObject {
    Vec3 scale;
    char pad0c[0x34];
    struct BoundTable *table;
    unsigned char index;
};

extern void func_0814F0(Vec3 *, Vec3 *, struct BoundShape *);
extern void func_081430(float *, float *, const float *, const float *);
extern void func_119270(Vec3 *, Vec3 *, const Vec3 *, const Vec3 *,
                        const Vec3 *, const Vec3 *);
extern float sqrtf(float);

int func_082420(Vec3 *low, Vec3 *high, struct BoundObject *object)
{
    struct BoundRecord *record;
    struct BoundList *first;
    struct BoundList *second;
    struct BoundPoints *points;
    Vec3 lows[4];
    Vec3 highs[4];
    Vec3 next_low;
    Vec3 next_high;
    struct ShapeSlot *slot;
    struct ShapeSlot *end;
    int count = 0;
    int i;
    float scale;

    if (object->table == 0)
        return 0;
    record = (struct BoundRecord *)((unsigned int)object->table->records +
                                   object->index * sizeof(*record));
    if (record == 0)
        return 0;
    first = record->first;
    second = record->second;
    points = record->points;

    if (first != 0 && first->count != 0) {
        slot = first->shapes;
        end = slot + first->count;
        if (slot != end) {
            func_0814F0(&lows[0], &highs[0], (struct BoundShape *)slot++);
            while (slot != end) {
                func_0814F0(&next_low, &next_high, (struct BoundShape *)slot++);
                func_119270(&lows[0], &highs[0], &lows[0], &highs[0],
                            &next_low, &next_high);
            }
        }
        count = 1;
    }
    if (second != 0 && second->count != 0) {
        Vec3 *lo = &lows[count];
        Vec3 *hi = &highs[count];
        count++;
        slot = second->shapes;
        end = slot + second->count;
        if (slot != end) {
            func_0814F0(lo, hi, (struct BoundShape *)slot++);
            while (slot != end) {
                func_0814F0(&next_low, &next_high, (struct BoundShape *)slot++);
                func_119270(lo, hi, lo, hi, &next_low, &next_high);
            }
        }
    }
    if (points != 0) {
        next_low.x = (points->first.x + points->second.x) * 0.5f;
        next_low.y = (points->first.y + points->second.y) * 0.5f;
        next_low.z = (points->first.z + points->second.z) * 0.5f;
        next_high.x = next_low.x - points->first.x;
        next_high.y = next_low.y - points->first.y;
        next_high.z = next_low.z - points->first.z;
        func_081430(&lows[count].x, &highs[count].x, &next_low.x, &next_high.x);
        count++;
    }
    if (count == 0)
        return 0;

    *low = lows[0];
    *high = highs[0];
    for (i = 1; i < count; i++)
        func_119270(low, high, low, high, &lows[i], &highs[i]);

    scale = sqrtf(object->scale.x * object->scale.x +
                  object->scale.y * object->scale.y +
                  object->scale.z * object->scale.z);
    low->x *= scale;
    low->y *= scale;
    low->z *= scale;
    high->x *= scale;
    high->y *= scale;
    high->z *= scale;
    return 1;
}
