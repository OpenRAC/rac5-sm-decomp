/* RAC5 role
 * Symbol: func_020ED0
 * Name: ProbeGroundBelow
 * Kind: descriptive
 * Subsystem: Collision / Ground probe
 * Confidence: high
 * Behavior: Tests the segment from a point down to the given depth against
 *   the level triangle grid, then against the grid or the shape list of every
 *   object collected near that segment. The surface record receives the
 *   normal, colour, object and node kind of the nearest hit. Returns 1 on a
 *   hit, with the depth written through the second argument, and 0 otherwise.
 * Evidence: func_11A4C8 reports the nearest triangle below a point with its
 *   depth, normal and colour, func_020690 does the same for a shape list, and
 *   func_09C170 collects the candidate nodes for the two regions at
 *   D_00246BF8. The meaning of the node kinds 2, 3 and 4 is only known from
 *   where each keeps its shape.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x020ED0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x020ED0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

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
    char pad18[0x34 - 0x18];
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

typedef struct Surface {
    float normal[3];
    short color[2];
    Obj *obj;
    int kind;
} Surface;

typedef struct Query {
    int pad00;
    float depth;
    void *grid;
    Shapes *shapes;
} Query;

extern char D_00246BF8[];
extern Node **D_00246CC8;
extern void *D_0021BD5C;

extern int func_11A4C8(float *depth, Surface *surface, short *color, Vec3 *pos, void *grid);
extern int func_09C170(Node **list, char *region, Vec4 *lo, Vec3 *hi, int a, int b);
extern int func_11B068(float *depth, Surface *surface, short *color, Vec3 *pos, void *grid, Obj *obj);
extern int func_020690(float *depth, Surface *surface, Vec3 *pos, void *items, int count, Obj *obj);

static __inline__ void Below(Vec4 *d, Vec3 *s, float depth)
{
    d->x = s->x;
    d->y = s->y - depth;
    d->z = s->z;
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

int func_020ED0(float depth, float *out, Surface *surface, Vec3 *pos, int a, int b)
{
    Vec4 low;
    Query query;
    Vec4 *lo;
    char *region;
    Node **cursor;
    Node **p;
    Node **end;
    Node *n;
    Obj *o;
    void **grid;
    Shapes **shapes;
    int hit;
    int count;

    query.depth = depth;
    hit = 0;
    if (func_11A4C8(&query.depth, surface, surface->color, pos, D_0021BD5C) != 0) {
        hit = 1;
        surface->kind = hit;
    }
    Below(&low, pos, query.depth);
    lo = &low;
    cursor = D_00246CC8;
    region = D_00246BF8;
    do {
        cursor += func_09C170(cursor, region, lo, pos, a, b);
        region += 0x68;
    } while (region < D_00246BF8 + 0xD0);
    count = cursor - D_00246CC8;
    p = D_00246CC8;
    end = p + count;
    for (; p != end; p++) {
        grid = &query.grid;
        shapes = &query.shapes;
        n = *p;
        o = GetShape(n, grid, shapes);
        if (query.grid != 0) {
            if (func_11B068(&query.depth, surface, surface->color, pos, query.grid, o) != 0) {
                hit = 1;
                surface->kind = n->kind;
                surface->obj = n->obj;
            }
        } else if (query.shapes != 0) {
            if (func_020690(&query.depth, surface, pos, query.shapes->items, query.shapes->count, o) != 0) {
                hit = 1;
                surface->kind = n->kind;
                surface->obj = n->obj;
                surface->color[0] = 0;
                surface->color[1] = 0;
            }
        }
    }
    if (hit) {
        *out = query.depth;
    }
    return hit;
}
