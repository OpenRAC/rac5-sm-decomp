/* RAC5 role
 * Symbol: func_1A0C20
 * Name: Lvl07Tower::activate
 * Kind: inferred
 * Subsystem: Level 07 / Tower
 * Confidence: high
 * Behavior: Starts a tower. It relocates the path pointer and a second
 *   pointer of the level record, and fails when either is empty, when the path
 *   is empty or when the path kind is not 2. It then moves the object to the
 *   first path point, sets object flags 0x30, fills its grid node, builds the
 *   grid flags from the model entry and enters the bounding box into the
 *   normal or the large-object grid. Returns 1 on success.
 * Evidence: The class table places this function in the activate slot of
 *   Lvl07Tower. The grid insertion uses func_083F28 for the bounds and
 *   func_0973F8 for the insertion, as in the other activate functions.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A0C20; one complete USA placement
 */

/* LEVEL_07.REL:0x1A0C20 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

typedef struct Ent {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x1C];
} Ent;

typedef struct Model {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x37];
    unsigned char b3F;
} Model;

typedef struct Inner {
    int w00;
    char pad_04[0xA];
    unsigned char bE;
    unsigned char bF;
    Obj *obj;
    int w14;
} Inner;

typedef struct Path {
    char pad_00[4];
    float *pts;
    int w08;
    char pad_0C[8];
    unsigned short kind;
} Path;

typedef struct Info {
    Path *path;
    void *extra;
} Info;

struct Obj {
    char pad_00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char b44;
    char pad_45[0xF];
    Info *info;
    Inner *in;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float f70;
};

typedef struct Pool {
    char pad[0x68];
} Pool;

extern int D_0021B094;
extern Pool D_00244FF8[];

extern int func_083F28(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_0973F8(Pool *pool, Inner *in, Vec4 *lo, Vec4 *hi, unsigned int flags);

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
    func_0973F8(&D_00244FF8[far], in, lo, hi, flags);
}

static __inline__ int Relocate(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_0021B094 + *p;
    return 1;
}

static __inline__ void SetPos(Obj *o, float *p)
{
    float *d = &o->pos.x;

    d[0] = p[0];
    d[1] = p[1];
    d[2] = p[2];
}

int func_1A0C20(Obj *o)
{
    Info *info;
    Inner *in;
    Ent *ent;
    Vec4 lo;
    Vec4 hi;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int fl2;

    info = o->info;
    in = o->in;
    if (!Relocate((int *)&info->path)) {
        return 0;
    }
    if (info->path->w08 == 0) {
        return 0;
    }
    if (info->path->kind != 2) {
        return 0;
    }
    if (!Relocate((int *)&info->extra)) {
        return 0;
    }
    SetPos(o, info->path->pts);
    o->f70 = 0.0f;
    o->flags |= 0x30;
    in->bE = 2;
    in->obj = o;
    in->w14 = 0;
    in->w00 = 0;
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
    if (func_083F28(&lo, &hi, o) != 0) {
        Spawn(in, &lo, &hi, fl2, IsFar(&lo, &hi));
    }
    return 1;
}
