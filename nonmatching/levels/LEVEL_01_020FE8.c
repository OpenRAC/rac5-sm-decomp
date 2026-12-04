/* USA LEVEL_01.REL:0x020FE8. pinned links 496 of 608 bytes.
 * 150 differing words, first at +0x0. No matching credit.
 * Audit the dispatch output layout and compare the region cursor and switch lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char fields[0x68];
} Region;

typedef struct {
    int type;
    float params[9];
} Shape;

typedef struct {
    unsigned char count;
    char reserved[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char reserved[0x0c];
    ShapeList *shape_list;
    char reserved_10[4];
    const void *capsule;
    char reserved_18[0x1c];
} ClassEntry;

typedef struct {
    char reserved[4];
    ClassEntry *entries;
    const void *capsule;
} ObjectClass;

typedef struct {
    char matrix_and_fields[0x40];
    ObjectClass *class_data;
    unsigned char class_index;
} Object;

typedef struct {
    char reserved[2];
    unsigned char type;
    char reserved_03;
    Object *object;
} Entry;

typedef struct {
    float point[3];
    unsigned short attributes[2];
    Object *object;
    unsigned int type;
} Hit;

extern Region D_0022F6F8[2];
extern Entry **D_0022F7C8;

extern int func_095EA8(Entry **, Region *, const Vec3 *, const Vec3 *,
                       unsigned int, unsigned int, float);
extern int func_1168D8(float *, float *, unsigned short *, const Vec3 *,
                       const Vec3 *, const void *, Object *, int, float);
extern int func_01FF48(float *, void *, void *, void *, Shape *, int, float *, float);

int func_020FE8(Hit *hits, int capacity, const Vec3 *origin, const Vec3 *direction,
                unsigned int flags, unsigned int filter, float distance)
{
    Entry **end = D_0022F7C8;
    Region *region = D_0022F6F8;
    Entry **begin;
    Entry **cursor;
    int count = 0;

    do {
        end += func_095EA8(end, region, origin, direction, flags, filter, distance);
        ++region;
    } while (region < D_0022F6F8 + 2);

    begin = D_0022F7C8;
    for (cursor = begin; cursor != end; ++cursor) {
        Entry *entry = *cursor;
        Object *object;
        const void *capsule;
        ShapeList *list;
        Hit *hit;

        switch (entry->type) {
        case 2: {
            ClassEntry *type;
            object = entry->object;
            type = &object->class_data->entries[object->class_index];
            capsule = type->capsule;
            list = type->shape_list;
            break;
        }
        case 3:
        case 4:
            object = entry->object;
            capsule = object->class_data->capsule;
            list = 0;
            break;
        default:
            continue;
        }

        hit = hits + count;
        if (capsule != 0) {
            if (!func_1168D8(&distance, hit->point, hit->attributes, origin, direction,
                             capsule, object, 0, distance)) {
                continue;
            }
            ++count;
            hit->type = entry->type;
            hit->object = entry->object;
        } else {
            if (list == 0 ||
                !func_01FF48(&distance, hit->point, (void *)origin, (void *)direction,
                             list->shapes, list->count, (float *)object, distance)) {
                continue;
            }
            ++count;
            hit->type = entry->type;
            hit->attributes[1] = 0;
            hit->object = entry->object;
            hit->attributes[0] = 0;
        }
        if (count >= capacity) {
            break;
        }
    }
    return count;
}
