/* RAC5 role
 * Symbol: func_01FC88
 * Name: PushSphereOutOfObjects
 * Kind: inferred
 * Subsystem: Collision / Queries
 * Confidence: medium
 * Behavior: Moves a point according to the level grid with the given radius,
 *   then gathers every object whose bounds touch the cube around the point
 *   from the two spatial indexes. For each object it runs the sphere against
 *   the object's own collision grid when it has one, and otherwise against its
 *   list of simple shapes.
 * Evidence: func_116BC8 receives the point, the grid D_0021B09C and the
 *   radius, func_097928 collects the nodes, and func_115B78 and func_01F320
 *   receive the same point with the grid or the shape list of the object. That
 *   these calls correct the point instead of only testing it is inferred from
 *   their ignored results.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01FC88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01FC88 */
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

extern Cell D_00244FF8[2];
extern Node **D_002450C8;
extern void *D_0021B09C;

extern int func_116BC8(Vec3 *p, void *grid, float r);
extern int func_097928(Node **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern int func_115B78(Vec3 *p, float r, void *grid, Obj *o);
extern void func_01F320(Vec3 *p, float r, void *items, int count, Obj *o);

static __inline__ Node **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Node **list = D_002450C8;
    Cell *cell = D_00244FF8;

    do {
        list += func_097928(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_00244FF8 + 2);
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

void func_01FC88(Vec3 *p, int a, int b, float r)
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

    func_116BC8(p, D_0021B09C, r);
    lo.x = p->x - r;
    lo.y = p->y - r;
    lo.z = p->z - r;
    hi.x = p->x + r;
    hi.y = p->y + r;
    hi.z = p->z + r;
    list = Gather(&lo, &hi, a, b);
    n = list - D_002450C8;
    q = D_002450C8;
    end = q + n;
    for (; q != end; q++) {
        grid = &query.grid;
        shapes = &query.shapes;
        node = *q;
        o = GetShape(node, grid, shapes);
        if (query.grid != 0)
            func_115B78(p, r, query.grid, o);
        else if (query.shapes != 0)
            func_01F320(p, r, query.shapes->items, query.shapes->count, o);
    }
}
