/* RAC5 role
 * Symbol: func_01E9B8
 * Name: PushSphereOutOfObjects
 * Kind: inferred
 * Subsystem: Collision / Queries
 * Confidence: medium
 * Behavior: Moves a point according to the level grid with the given radius,
 *   then gathers every object whose bounds touch the cube around the point
 *   from the two spatial indexes. For each object it runs the sphere against
 *   the object's own collision grid when it has one, and otherwise against its
 *   list of simple shapes.
 * Evidence: func_10CF68 receives the point, the grid D_001F089C and the
 *   radius, func_0921F8 collects the nodes, and func_10BF18 and func_01E050
 *   receive the same point with the grid or the shape list of the object. That
 *   these calls correct the point instead of only testing it is inferred from
 *   their ignored results.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x01E9B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x01E9B8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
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

typedef struct Query {
    float depth;
    void *grid;
    Shapes *shapes;
} Query;

extern Cell D_00216E78[2];
extern Node **D_00216F48;
extern void *D_001F089C;

extern int func_10CF68(Vec3 *p, void *grid, float r);
extern int func_0921F8(Node **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern int func_10BF18(Vec3 *p, float r, void *grid, Obj *o);
extern void func_01E050(Vec3 *p, float r, void *items, int count, Obj *o);

static __inline__ Node **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Node **list = D_00216F48;
    Cell *cell = D_00216E78;

    do {
        list += func_0921F8(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_00216E78 + 2);
    return list;
}

static __inline__ Obj *GetShape(Node *n, void **grid, Shapes **shapes)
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

void func_01E9B8(Vec3 *p, int a, int b, float r)
{
    Vec3 lo;
    Vec3 hi;
    Query query;
    Node **list;
    Node **q;
    Node **end;
    Node *node;
    Obj *o;
    void **grid;
    Shapes **shapes;
    int n;

    func_10CF68(p, D_001F089C, r);
    lo.x = p->x - r;
    lo.y = p->y - r;
    lo.z = p->z - r;
    hi.x = p->x + r;
    hi.y = p->y + r;
    hi.z = p->z + r;
    list = Gather(&lo, &hi, a, b);
    n = list - D_00216F48;
    q = D_00216F48;
    end = q + n;
    for (; q != end; q++) {
        grid = &query.grid;
        shapes = &query.shapes;
        node = *q;
        o = GetShape(node, grid, shapes);
        if (query.grid != 0)
            func_10BF18(p, r, query.grid, o);
        else if (query.shapes != 0)
            func_01E050(p, r, query.shapes->items, query.shapes->count, o);
    }
}
