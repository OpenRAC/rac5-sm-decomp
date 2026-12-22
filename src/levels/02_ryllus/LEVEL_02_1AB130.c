/* RAC5 role
 * Symbol: func_1AB130
 * Name: ActivateMovedObject
 * Kind: descriptive
 * Subsystem: Actors / Moving props
 * Confidence: high
 * Behavior: Activation callback of a moved object. It turns the stored
 *   offset of the linked object into a pointer and returns 0 when there is
 *   none, when func_028FB8 reports the object's id, or when its model hash is
 *   not in the variant table. Otherwise it stores the variant index and a
 *   sound, prepares the collision proxy, builds the category mask, registers
 *   the bounding box in the small or large list and returns 1.
 * Evidence: The body is the activate slot of MovedObject. func_130418 looks
 *   up the sound by its signature, func_088610 fills the box corners and
 *   func_09BC40 registers the proxy in the table D_00246BF8. The meaning of
 *   the id tested by func_028FB8 is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AB130; one complete USA placement
 */

/* LEVEL_02.REL:0x1AB130 */
typedef struct Obj Obj;

typedef struct Ent {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad_18[8];
    unsigned int hash;
    char pad_24[0x10];
} Ent;

typedef struct Model {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x37];
    unsigned char b3F;
} Model;

typedef struct Res {
    char pad_00[0x40];
    int w40;
} Res;

typedef struct Hdr {
    int link;
    char pad_04[0xC];
    struct GDE_Sound *sound;
} Hdr;

typedef struct Rec {
    int w0;
    char pad_04[0xA];
    unsigned char bE;
    unsigned char bF;
    Obj *obj;
    int w14;
} Rec;

struct Obj {
    char pad_00[0x40];
    Model *model;
    unsigned char b44;
    unsigned char b45;
    unsigned char b46;
    char pad_47[0xD];
    Hdr *hdr;
    Rec *rec;
    int w5C;
    char pad_60[4];
    unsigned int flags;
};

typedef struct Pool {
    char pad[0x68];
} Pool;

extern char *D_0021BD54;
extern const unsigned int D_0023C308[1];
extern Pool D_00246BF8[];

extern int func_028FB8(int a);
extern struct GDE_Sound *func_130418(unsigned int signature);
extern int func_088610(float *lo, float *hi, Obj *o);
extern void func_09BC40(Pool *pool, Rec *rec, float *lo, float *hi, unsigned int flags);

static __inline__ int ResolveLink(int *link)
{
    Res *target;

    if (*link == 0)
        return 0;
    target = (Res *)(D_0021BD54 + *link);
    if (target->w40 == 0) {
        *link = 0;
        return 0;
    }
    *link = (int)target;
    return 1;
}

static __inline__ void RegisterProxy(Obj *o, Rec *rec, unsigned int style)
{
    float lo[4];
    float hi[4];
    float dx;
    float dz;
    int far;

    if (func_088610(lo, hi, o)) {
        dx = hi[0] - lo[0];
        dz = hi[2] - lo[2];
        if (8.0f < dx || 8.0f < dz)
            far = 1;
        else
            far = 0;
        rec->bF = far;
        func_09BC40(&D_00246BF8[far], rec, lo, hi, style);
    }
}

int func_1AB130(Obj *o)
{
    Hdr *hdr;
    Rec *rec;
    Ent *ent;
    unsigned int hash;
    unsigned int i;
    unsigned int base;
    unsigned int style;

    hdr = o->hdr;
    rec = o->rec;
    if (!ResolveLink(&hdr->link))
        return 0;
    if (func_028FB8(o->w5C) != 0)
        return 0;
    hash = o->model->ents[o->b44].hash;
    o->b46 = 0xFF;
    for (i = 0; i < 1; i++) {
        if (D_0023C308[i] == hash) {
            o->b46 = i;
            break;
        }
    }
    if (o->b46 == 0xFF)
        return 0;
    hdr->sound = func_130418(0x35A61DB1);
    rec->obj = o;
    rec->bE = 2;
    rec->w14 = 0;
    rec->w0 = 0;
    base = o->flags & 0x1420;
    ent = &o->model->ents[o->b44];
    style = base | 1;
    if (ent->w0C != 0)
        style = base | 0x81;
    if (ent->w10 != 0)
        style |= 0x100;
    if (ent->w14 != 0)
        style |= 0x200;
    if (o->model->b3F == 1)
        style |= 0x800;
    if ((o->flags >> 3) & 1)
        style |= 0x400;
    RegisterProxy(o, rec, style);
    return 1;
}
