/* USA LEVEL_15.REL [0x018418, 0x018600).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 464/488 linked bytes, 109 differing words,
 * first differing word +0x8.
 * LEVEL_16, LEVEL_17, LEVEL_18, LEVEL_19, LEVEL_20, LEVEL_22: 464/488 linked bytes, 115 differing words,
 * first differing word +0x4.
 *
 * Retry: Recover the query-count and shape-selector types, review twelve read-only leads, and
 * resolve placement-specific local calls and data through the reviewed linker contract.
 */

typedef struct {
    float x, y, z;
} Point;

typedef struct Object Object;
typedef struct Shape Shape;
typedef struct Box Box;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *items;
} ShapeList;

typedef struct {
    char pad00[0x0C];
    ShapeList *shape[2];
    Box *box;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char collisionClass;
} ObjectClass;

struct Object {
    float transform[16];
    ObjectClass *type;
    unsigned char model;
};

typedef struct {
    char pad00[4];
    Object *object;
} QueryHit;

typedef struct {
    char data[0x68];
} QueryLayers;

extern QueryLayers D_00177878[2];
extern QueryHit **D_00177948;
extern int func_079960(QueryHit **hits, QueryLayers *layer, Point *low, Point *high,
                       unsigned int kind, unsigned int mask);
extern int func_01ACB8(float radius, Point *center, Shape *items, int count, float *transform);
extern int func_0D7FE8(float radius, float *center, Box *box, float *transform);

int func_018418(Object **result, int capacity, Point *center, unsigned int kind,
                unsigned int mask, unsigned int classes, int detail, float radius)
{
    QueryLayers *layer;
    QueryHit **end;
    QueryHit **hit;
    Point low;
    Point high;
    int count;

    layer = D_00177878;
    count = 0;
    end = D_00177948;
    high.x = center->x + radius;
    high.y = center->y + radius;
    high.z = center->z + radius;
    low.x = center->x - radius;
    low.y = center->y - radius;
    low.z = center->z - radius;
    do {
        end += func_079960(end, layer, &low, &high, kind, mask);
        layer++;
    } while (layer < D_00177878 + 2);
    hit = D_00177948;
    while (hit != end) {
        Object *obj = (*hit)->object;
        if ((classes >> (obj->type->collisionClass & 31)) & 1) {
            Model *model = &obj->type->models[obj->model];
            ShapeList *list = model->shape[detail];
            int accepted;
            if (list != 0)
                accepted = func_01ACB8(radius, center, list->items, list->count, obj->transform);
            else
                accepted = func_0D7FE8(radius, &center->x, model->box, obj->transform);
            if (accepted) {
                result[count++] = obj;
                if (count == capacity)
                    break;
            }
        }
        hit++;
    }
    return count;
}
