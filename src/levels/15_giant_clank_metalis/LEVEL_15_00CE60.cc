/* RAC5 role
 * Symbol: func_00CE60
 * Name: SweepQuery
 * Kind: descriptive
 * Subsystem: Collision / Sweeps
 * Confidence: high
 * Behavior: Runs a prepared sweep query against the level grid, when there
 *   is one, and against every object that lies in its bounds: objects with a
 *   triangle grid go to func_00C7F8, objects with a shape list to func_00CBE8.
 *   When a hit was found it adds the push to the start point, writes the end
 *   point, two values and the hit normal back to the query and returns 1;
 *   otherwise it writes the unobstructed end values and returns 0.
 * Evidence: func_00C070 sets the nearest distance to 1e30, the value tested
 *   at the end, and func_079960 appends the objects of the two cells at
 *   D_00177878 to the list D_00177948. The meaning of the two values is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x00CE60, LEVEL_21.REL + 0x00CE60; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x00CE60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char count;
    char pad_01[3];
    void *items;
} Shapes;

typedef struct {
    char pad_00[0xC];
    Shapes *shapes;
    int pad_10;
    void *grid;
    char pad_18[0x34 - 0x18];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    void *grid;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    unsigned char part;
} Obj;

typedef struct {
    char pad_00[2];
    unsigned char kind;
    char pad_03;
    Obj *obj;
} Node;

typedef struct {
    char pad_00[0x68];
} Cell;

typedef struct {
    char pad_00[0xC];
    Vec3 end_0C;
    Vec3 start_18;
    char pad_24[8];
    Vec3 normal_2C;
    float value_38;
    float value_3C;
} Query;

typedef struct {
    char pad_00[0x5C];
    Vec3 low_5C;
    Vec3 high_68;
    Vec3 push_74;
    Vec3 hit_end_80;
    int pad_8C;
    float hit_value_90;
    float hit_value_94;
    Vec3 end_98;
    float value_A4;
    float value_A8;
    float value_AC;
    Vec3 normal_B0;
    float nearest_BC;
    float nearest_C0;
    char pad_C4[0xD0 - 0xC4];
} Work;

extern Cell D_00177878[2];
extern Node **D_00177948;

extern "C" void func_00C070(Work *work, Query *query);
extern "C" unsigned int func_0D6548(void);
extern "C" void func_00C3B8(Work *work, Query *query, unsigned int grid);
extern "C" int func_079960(Node **list, Cell *cell, Vec3 *lo, Vec3 *hi, int a, int b);
extern "C" void func_00C7F8(Work *work, Query *query, void *grid, Obj *o);
extern "C" void func_00CBE8(Work *work, Query *query, void *shapes, int count, Obj *o);

static inline void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline Node **Gather(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Node **list = D_00177948;
    Cell *cell = D_00177878;

    do {
        list += func_079960(list, cell, lo, hi, a, b);
        cell++;
    } while (cell < D_00177878 + 2);
    return list;
}

static inline unsigned char GetKind(Node *n)
{
    return n->kind;
}

static inline unsigned char GetCount(Shapes *shapes)
{
    return shapes->count;
}

static inline Obj *GetShape(Node *n, void **grid, Shapes **shapes)
{
    Obj *o;
    Obj *t;
    Part *part;

    switch (GetKind(n)) {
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

extern "C" int func_00CE60(Query *query, int a, int b)
{
    Work work;
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    void *grid;
    Shapes *shapes;
    Node **list;
    Node **p;
    Node **end;
    Obj *o;
    int n;

    func_00C070(&work, query);
    if (func_0D6548() != 0) {
        func_00C3B8(&work, query, func_0D6548());
    }
    list = Gather(&work.low_5C, &work.high_68, a, b);
    n = list - D_00177948;
    p = D_00177948;
    end = p + n;
    for (; p != end; p++) {
        o = GetShape(*p, &grid, &shapes);
        if (grid != 0) {
            func_00C7F8(&work, query, grid, o);
        } else if (shapes != 0) {
            func_00CBE8(&work, query, shapes->items, GetCount(shapes), o);
        }
    }
    if (work.nearest_BC == 1.0e30f) {
        query->end_0C = work.end_98;
        query->value_3C = work.value_AC;
        query->value_38 = work.value_A8;
        return 0;
    }
    Add(&query->start_18, &query->start_18, &work.push_74);
    query->end_0C = work.hit_end_80;
    query->value_3C = work.hit_value_94;
    query->value_38 = work.hit_value_90;
    query->normal_2C = work.normal_B0;
    return 1;
}
