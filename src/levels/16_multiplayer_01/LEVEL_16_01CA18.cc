/* RAC5 role
 * Symbol: func_01CA18
 * Name: SweepConeAgainstWorld
 * Kind: descriptive
 * Subsystem: Collision / Sweep tests
 * Confidence: high
 * Behavior: Sweeps a round volume whose radius changes linearly from the
 *   first to the second value along a segment. It first clips the length
 *   against the level grid, then against every object that the spatial index
 *   returns for the bounds of the clipped sweep, using the collision mesh of
 *   the object or else its shape list. It returns the free length, and returns
 *   early when that length is almost zero.
 * Evidence: func_01C118 computes the bounds of the sweep, func_0F1920
 *   returns the level grid, func_086688 gathers list entries of the two
 *   regions of D_001DE3F8, and func_01BF10, func_01C1F8 and func_01C510 each
 *   return a shortened length. The caller at 0x005D30 subtracts a margin from
 *   the result. The object kinds 2, 3 and 4 have no known names.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x01CA18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x01CA18 */
extern "C" {
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Shapes {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct Part {
    char pad00[0xC];
    Shapes *shapes;
    int pad10;
    void *grid;
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    void *grid;
} Model;

typedef struct Obj {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Obj;

typedef struct Node {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Obj *obj;
} Node;

typedef struct Cell {
    char pad00[0x68];
} Cell;

extern Cell D_001DE3F8[2];
extern Node **D_001DE4C8;

extern void func_01C118(Vec3 *lo, Vec3 *hi, Vec3 *from, Vec3 *to, Vec3 *dir, float r0, float r1);
extern unsigned int func_0F1920(void);
extern float func_01BF10(Vec3 *from, Vec3 *dir, float len, float r0, float slope, Vec3 *lo, Vec3 *hi, unsigned int grid, int mask);
extern int func_086688(Node **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern float func_01C1F8(Vec3 *from, Vec3 *dir, float len, float r0, float slope, void *grid, Obj *o, int mask);
extern float func_01C510(Vec3 *from, Vec3 *dir, float len, float r0, float slope, void *items, int count, Obj *o);

static inline void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline float Slope(float a, float b, float len)
{
    float range = b - a;

    return range / len;
}

static inline Node **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Node **list = D_001DE4C8;
    Cell *cell = D_001DE3F8;

    do {
        list += func_086688(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_001DE3F8 + 2);
    return list;
}

static inline Obj *GetShape(Node *n, void **grid, Shapes **shapes)
{
    Obj *o;
    Obj *t;
    Part *part;

    switch (n->kind) {
    case 2:
        t = n->obj;
        part = &t->model->parts[t->part];
        *grid = part->grid;
        *shapes = part->shapes;
        o = t;
        break;
    case 3:
        o = n->obj;
        *grid = o->model->grid;
        *shapes = 0;
        break;
    case 4:
        o = n->obj;
        *grid = o->model->grid;
        *shapes = 0;
        break;
    default:
        *grid = 0;
        *shapes = 0;
        break;
    }
    return o;
}

/* An object without data whose constructor and destructor do nothing: its address is still formed, which keeps a stack slot. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

float func_01CA18(Vec3 *from, Vec3 *dir, int a, int b, int mask, float len, float r0, float r1)
{
    Vec3 to;
    Vec3 lo;
    Vec3 hi;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    void *grid;
    Shapes *shapes;
    Node **list;
    Node **q;
    Node **end;
    Obj *o;
    float slope;
    int n;

    AddScaled(&to, from, dir, len);
    func_01C118(&lo, &hi, from, &to, dir, r0, r1);
    slope = Slope(r0, r1, len);
    len = func_01BF10(from, dir, len, r0, slope, &lo, &hi, func_0F1920(), mask);
    if (len < 0.00048828125f)
        return len;
    AddScaled(&to, from, dir, len);
    func_01C118(&lo, &hi, from, &to, dir, r0, r0 + slope * len);
    list = Gather(&lo, &hi, a, b);
    n = list - D_001DE4C8;
    q = D_001DE4C8;
    end = q + n;
    for (; q != end; q++) {
        o = GetShape(*q, &grid, &shapes);
        if (grid != 0)
            len = func_01C1F8(from, dir, len, r0, slope, grid, o, mask);
        else if (shapes != 0)
            len = func_01C510(from, dir, len, r0, slope, shapes->items, shapes->count, o);
        else
            continue;
        if (len < 0.00048828125f)
            return len;
    }
    return len;
}
}
