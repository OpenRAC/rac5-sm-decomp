/* RAC5 role
 * Symbol: func_018418
 * Name: CollectObjectsInSphere
 * Kind: descriptive
 * Subsystem: Collision / Object queries
 * Confidence: high
 * Behavior: Collects the objects that touch a sphere, up to the given
 *   capacity, and returns their number. It asks both object grids for the
 *   entries inside the box around the sphere, keeps the objects whose model
 *   kind is in the class mask, and tests each one with its shape list of the
 *   chosen detail level, or with its box when it has none.
 * Evidence: func_079960 lists the entries of one grid between two corners,
 *   func_01ACB8 tests a list of shapes and func_0D7FE8 tests a box against a
 *   sphere. The meaning of the two flag words of the grid query is not
 *   established. The scoped object without data in the source stands for 4
 *   bytes of the retail frame that no retail instruction touches.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x018418, LEVEL_21.REL + 0x018418; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x018418 */
typedef struct Point {
    float x;
    float y;
    float z;
} Point;

typedef struct Object Object;
typedef struct Shape Shape;
typedef struct Box Box;

typedef struct ShapeList {
    unsigned char count;
    char pad01[3];
    Shape *items;
} ShapeList;

typedef struct Part {
    char pad00[0xC];
    ShapeList *shapes[2];
    Box *box;
    char pad18[0x1C];
} Part;

typedef struct ObjectClass {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} ObjectClass;

struct Object {
    float transform[16];
    ObjectClass *type;
    unsigned char part;
};

typedef struct Hit {
    char pad00[4];
    Object *object;
} Hit;

typedef struct Pool {
    char data[0x68];
} Pool;

extern "C" {
extern Pool D_00177878[2];
extern Hit **D_00177948;

extern int func_079960(Hit **out, Pool *pool, Point *low, Point *high, int a, int b);
extern int func_01ACB8(Point *a, Shape *items, float x, int n, float *m);
extern int func_0D7FE8(float scale, float *pos, Box *box, float *m);
}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int QueryPools(Point *low, Point *high, int a, int b)
{
    Hit **out = D_00177948;
    unsigned int i;

    for (i = 0; i < 2; i++)
        out += func_079960(out, &D_00177878[i], low, high, a, b);
    return out - D_00177948;
}

static inline int QuerySphere(const Point *center, float radius, int a, int b)
{
    Point low;
    Point high;

    low.x = center->x - radius;
    low.y = center->y - radius;
    low.z = center->z - radius;
    high.x = center->x + radius;
    high.y = center->y + radius;
    high.z = center->z + radius;
    return QueryPools(&low, &high, a, b);
}

static inline int Touches(Point *center, float radius, Object *o, int detail)
{
    Part *part = &o->type->parts[o->part];
    ShapeList *list = part->shapes[detail];

    if (list != 0)
        return func_01ACB8(center, list->items, radius, list->count, o->transform);
    return func_0D7FE8(radius, &center->x, part->box, o->transform);
}

extern "C" int func_018418(Object **result, int capacity, Point *center, int a, int b, int classes, int detail, float radius)
{
    int count = 0;
    int hits = QuerySphere(center, radius, a, b);
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    Hit **hit = D_00177948;
    Hit **end = hit + hits;

    for (; hit != end; hit++) {
        Object *o = (*hit)->object;

        if (((classes >> o->type->kind) ^ 1) & 1)
            continue;
        if (Touches(center, radius, o, detail)) {
            result[count++] = o;
            if (count == capacity)
                break;
        }
    }
    return count;
}
