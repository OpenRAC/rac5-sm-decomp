/* RAC5 role
 * Symbol: func_07F7E0
 * Name: ComputeCollisionBounds
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: high
 * Behavior: Computes the bounding box of one collision part, selected by an
 *   index byte in a table of the object. It unions the bounds of up to two
 *   shape groups and one box, multiplies both corners by the length of the
 *   object's scale vector and returns 1. It returns 0 when the table or the
 *   part is missing or the part has no shape.
 * Evidence: func_07E780 gives the bounds of one shape, func_07E6B0 the
 *   bounds of the box from its center and half size, and func_116ED8 merges
 *   two boxes. The two corners are written to the first two arguments. The
 *   meaning of the two shape groups is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x07F7E0; 26 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x07F7E0 */
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Shape {
    char pad0[0x28];
} Shape;

typedef struct Group {
    unsigned char count;
    char pad1[3];
    Shape *items;
} Group;

typedef struct Box {
    char pad0[0x34];
    V3 min;
    V3 max;
} Box;

typedef struct Part {
    char pad0[0xC];
    Group *gA;
    Group *gB;
    Box *box;
    char pad18[0x34 - 0x18];
} Part;

typedef struct Tab {
    char pad0[4];
    Part *parts;
} Tab;

typedef struct Obj {
    V3 scale;
    char pad0C[0x40 - 0xC];
    Tab *tab;
    unsigned char idx;
} Obj;

extern float sqrtf(float x);

extern void func_07E780(V3 *lo, V3 *hi, Shape *s);
extern void func_07E6B0(V3 *lo, V3 *hi, const V3 *p, const V3 *q);
extern void func_116ED8(V3 *outLo, V3 *outHi, V3 *aLo, V3 *aHi, V3 *bLo, V3 *bHi);

static inline void GroupBounds(V3 *lo, V3 *hi, Group *g)
{
    Shape *p = g->items;
    Shape *end = p + g->count;
    V3 tl;
    V3 th;

    if (p == end)
        return;
    func_07E780(lo, hi, p);
    p++;
    while (p != end) {
        func_07E780(&tl, &th, p);
        p++;
        func_116ED8(lo, hi, lo, hi, &tl, &th);
    }
}

static inline void BoxBounds(V3 *lo, V3 *hi, Box *b)
{
    V3 *min = &b->min;
    V3 *max = &b->max;
    V3 c;
    V3 e;

    float x = min->x + max->x;
    float y = min->y + max->y;
    float z = min->z + max->z;

    x = x * 0.5f;
    y = y * 0.5f;
    z = z * 0.5f;
    c.x = x;
    c.y = y;
    c.z = z;
    e.x = c.x - min->x;
    e.y = c.y - min->y;
    e.z = c.z - min->z;
    func_07E6B0(lo, hi, &c, &e);
}

static inline void Copy(V3 *d, const V3 *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Scale(V3 *v, float s)
{
    float x = v->x * s;
    float y = v->y * s;
    float z = v->z * s;

    v->x = x;
    v->y = y;
    v->z = z;
}

int func_07F7E0(V3 *outLo, V3 *outHi, Obj *obj)
{
    Part *part;
    Group *ga;
    Group *gb;
    Box *bx;
    V3 lo[4];
    V3 hi[4];
    int n;
    int k;
    float len;

    if (obj->tab == 0)
        return 0;
    part = &obj->tab->parts[obj->idx];
    if (part == 0)
        return 0;
    n = 0;
    ga = part->gA;
    gb = part->gB;
    bx = part->box;
    if (ga != 0 && ga->count != 0) {
        GroupBounds(lo, hi, ga);
        n = 1;
    }
    if (gb != 0 && gb->count != 0) {
        GroupBounds(&lo[n], &hi[n], gb);
        n++;
    }
    if (bx != 0) {
        BoxBounds(&lo[n], &hi[n], bx);
        n++;
    }
    if (n != 0) {
        Copy(outLo, &lo[0]);
        Copy(outHi, &hi[0]);
        for (k = 1; k != n; k++)
            func_116ED8(outLo, outHi, outLo, outHi, &lo[k], &hi[k]);
        len = sqrtf(obj->scale.x * obj->scale.x + obj->scale.y * obj->scale.y + obj->scale.z * obj->scale.z);
        Scale(outLo, len);
        Scale(outHi, len);
        return 1;
    }
    return 0;
}
