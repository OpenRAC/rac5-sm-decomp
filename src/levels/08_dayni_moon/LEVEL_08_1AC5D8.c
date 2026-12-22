/* RAC5 role
 * Symbol: func_1AC5D8
 * Name: ActivateLevel08Door
 * Kind: descriptive
 * Subsystem: Actors / Doors
 * Confidence: high
 * Behavior: Activation callback of a level 8 door object. It returns 0
 *   unless the creation data holds its first two values and a third link whose
 *   object has flag 1. Otherwise it resets the collision body, stores a flag
 *   derived from rand(), builds the category mask from the object and its type
 *   record, registers the bounding box in the small or large list by its size,
 *   and returns 1.
 * Evidence: The body is the activate slot of Level08Door. func_089D30 fills
 *   the two box corners and func_09D490 registers the body in the table
 *   D_0027E978, whose second entry is used when the box is wider than 8 units.
 *   The meaning of the random flag and of the value 7.75 is still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AC5D8; one complete USA placement
 */

/* LEVEL_08.REL:0x1AC5D8 */
typedef struct Rec {
    char pad00[0x0C];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct Cfg {
    char pad00[4];
    Rec *recs;
    char pad08[0x37];
    unsigned char kind;
} Cfg;

typedef struct Link {
    char pad00[0x64];
    unsigned int flags;
} Link;

typedef struct Data {
    int a;
    int b;
    Link *c;
} Data;

typedef struct Body {
    int w0;
    int w4;
    int w8;
    char pad0C[2];
    unsigned char b0E;
    unsigned char b0F;
    struct Obj *owner;
    int w14;
    int w18;
    int w1C;
    int w20;
    float f24;
    char pad28[4];
    unsigned char b2C;
} Body;

typedef struct Obj {
    char pad00[0x40];
    Cfg *cfg;
    unsigned char idx;
    char pad45[0xF];
    Data *data;
    Body *body;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char b76;
    unsigned char b77;
} Obj;

typedef struct Pool {
    char pad[0x68];
} Pool;

extern Pool D_0027E978[];

extern int rand(void);
extern int func_089D30(float *lo, float *hi, Obj *o);
extern void func_09D490(Pool *p, Body *b, float *lo, float *hi, unsigned int flags);

int func_1AC5D8(Obj *o)
{
    Data *d;
    Body *b;
    Rec *rec;
    unsigned int base;
    unsigned int flags;
    float lo[4];
    float hi[4];
    float dx;
    float dz;
    int idx;
    int r;

    o->b76 = 0x50;
    o->b77 = 0x50;
    d = o->data;
    b = o->body;
    if (d->a == 0)
        return 0;
    if (d->b == 0)
        return 0;
    if (d->c == 0)
        return 0;
    if ((d->c->flags & 1) == 0)
        return 0;
    b->w1C = 0;
    b->w20 = 0;
    b->f24 = 7.75f;
    r = rand();
    b->owner = o;
    b->b2C = (r >> 30) != 0;
    b->b0E = 2;
    b->w18 = 0;
    b->w14 = 0;
    b->w0 = 0;
    base = o->flags & 0x1420;
    rec = &o->cfg->recs[o->idx];
    flags = base | 1;
    if (rec->f0C != 0)
        flags = base | 0x81;
    if (rec->f10 != 0)
        flags |= 0x100;
    if (rec->f14 != 0)
        flags |= 0x200;
    if (o->cfg->kind == 1)
        flags |= 0x800;
    if (((o->flags >> 3) & 1) != 0)
        flags |= 0x400;
    if (func_089D30(lo, hi, o) != 0) {
        dx = hi[0] - lo[0];
        dz = hi[2] - lo[2];
        if (8.0f < dx || 8.0f < dz)
            idx = 1;
        else
            idx = 0;
        b->b0F = idx;
        func_09D490(&D_0027E978[idx], b, lo, hi, flags);
    }
    return 1;
}
