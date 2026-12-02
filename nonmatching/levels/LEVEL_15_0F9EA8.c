/* USA LEVEL_15.REL [0x0F9EA8, 0x0FA1AC).
 * Isolated link with gnu-ee-trial-divpad-blockmove (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 808/772 linked bytes, 149 differing words,
 * first differing word +0x0.
 *
 * Retry: Recover the cursor and material base lifetimes while preserving the 80-byte copy. The
 * selected block-move route preserves the sqrtf site at both placements.
 */

typedef struct Span Span;

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    Point start;
    char pad0C[0x28];
    Span *head;
} Segment;

typedef struct {
    Segment *items;
    int count;
} List;

typedef struct {
    int index;
    float t;
} Query;

typedef struct {
    char pad00[0x2C];
    float radius;
    char pad30[0xC4];
} Material;

typedef struct {
    char pad00[8];
    float scale;
    char pad0C[0x44];
} Settings;

typedef struct {
    char pad00[0x30];
    Point position;
    char pad3C[8];
    unsigned char material;
} Object;

struct Span {
    Span *next;
    char pad04[8];
    Settings settings;
    Material *material;
    int begin;
    int end;
    float distance;
};

extern List D_002A8B5C;
extern Material *D_002ECBF0;
extern float func_133D80(void);
extern void func_12FDF8(int *query, int index);
extern void func_12FFA0(Query *query, List *list, Point *point);
extern float func_130100(List *list, Query *query);

void func_0F9EA8(Span *span, Object *obj, const Settings *settings)
{
    Segment *base = D_002A8B5C.items;
    int count = D_002A8B5C.count;
    float limit = func_133D80();
    float limitSquared = limit * limit;
    Point *center = &obj->position;
    Query query;
    Material *material;
    Segment *begin;
    Segment *end;
    float allowance;

    span->settings = *settings;
    func_12FDF8(&query.index, -1);
    func_12FFA0(&query, &D_002A8B5C, center);
    material = D_002ECBF0 + obj->material;
    allowance = settings->scale * material->radius;
    begin = base + query.index;
    while (begin != base) {
        float dx = begin->start.x - center->x;
        float dy = begin->start.y - center->y;
        float dz = begin->start.z - center->z;
        if (limit <= __builtin_sqrtf(dx * dx + dy * dy + dz * dz) - allowance)
            break;
        --begin;
    }
    end = base + query.index + 1;
    while (end != base + count) {
        float dx = center->x - end->start.x;
        float dy = center->y - end->start.y;
        float dz = center->z - end->start.z;
        if (limitSquared <= dx * dx + dy * dy + dz * dz)
            break;
        ++end;
    }
    span->material = material;
    span->begin = begin - base;
    span->end = end - base;
    span->distance = func_130100(&D_002A8B5C, &query);
    span->next = begin->head;
    begin->head = span;
}
