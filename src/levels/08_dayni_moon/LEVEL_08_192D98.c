/* RAC5 role
 * Symbol: func_192D98
 * Name: ActivateGravityCrystal
 * Kind: descriptive
 * Subsystem: Actors / Gravity crystal
 * Confidence: high
 * Behavior: Marks the object active, sets two flag bits and a value of 450
 *   at 0x70, and initializes the grid node inside its record. Builds the grid
 *   flags from the model entry, enters the object's box into one of two grid
 *   tables chosen by its size, calls func_193590, stores a random value
 *   between 2.5 and 3 and clears three bytes. Returns 1.
 * Evidence: The class callback table names this slot
 *   GravityCrystal::activate; func_089D30 fills the two corners of the box and
 *   func_09D490 enters the node into the grid. The use of the three cleared
 *   bytes is still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x192D98; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x192D98 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

typedef struct Ent Ent;

typedef struct Model {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x37];
    unsigned char b3F;
} Model;

struct Ent {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x1C];
};

typedef struct Inner {
    int w00;
    char pad_04[0xA];
    unsigned char bE;
    unsigned char bF;
    Obj *obj;
    int w14;
} Inner;

typedef struct Rec {
    char pad_00[4];
    Inner in;
    float f1C;
    float f20;
    char pad_24[0xA0];
    unsigned char flags[3];
} Rec;

struct Obj {
    char pad_00[0x40];
    Model *model;
    unsigned char b44;
    char pad_45[2];
    unsigned char b47;
    char pad_48[0x10];
    Rec *rec;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float f70;
};

typedef struct Pool {
    char pad[0x68];
} Pool;

extern Pool D_0027E978[];

extern int func_089D30(void *a, void *b, void *c);
extern void func_09D490(Pool *pool, Inner *in, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_193590(Obj *o);
extern int rand(void);

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Spawn(Inner *in, Vec4 *lo, Vec4 *hi, unsigned int flags, int far)
{
    in->bF = far;
    func_09D490(&D_0027E978[far], in, lo, hi, flags);
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return (float)rand() * 4.656612873077393e-10f * range + lo;
}

int func_192D98(Obj *o)
{
    Rec *rec;
    Inner *in;
    Ent *ent;
    Vec4 lo;
    Vec4 hi;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int fl2;
    unsigned int i;

    rec = o->rec;
    o->b47 = 1;
    o->f70 = 450.0f;
    o->flags |= 0x81000;
    in = &rec->in;
    in->obj = o;
    in->w14 = 0;
    in->bE = 2;
    rec->in.w00 = 0;
    ent = &o->model->ents[o->b44];
    base = o->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (ent->w0C == 0) {
        fl = alt;
    }
    if (ent->w10 != 0) {
        fl |= 0x100;
    }
    if (ent->w14 != 0) {
        fl |= 0x200;
    }
    if (o->model->b3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (func_089D30(&lo, &hi, in->obj) != 0) {
        Spawn(in, &lo, &hi, fl2, IsFar(&lo, &hi));
    }
    rec->f1C = 0.1f;
    func_193590(o);
    rec->f20 = RandRange(2.5f, 3.0f);
    for (i = 0; i < 3; i++) {
        rec->flags[i] = 0;
    }
    return 1;
}
