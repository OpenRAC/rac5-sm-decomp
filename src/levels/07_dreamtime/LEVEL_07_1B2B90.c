/* RAC5 role
 * Symbol: func_1B2B90
 * Name: ActivateViewObject
 * Kind: inferred
 * Subsystem: Objects / Camera view
 * Confidence: medium
 * Behavior: Activates an object that takes over the view. It sets the colour
 *   of its display object and copies the matrix of its record to it, switches
 *   the camera state to that matrix and creates the linked screen object once.
 *   The screen object gets the same matrix. Kind 1 and kind 2 then start
 *   different animations on the display object, the camera model and the
 *   screen object. Finally two setup routines run and the phase becomes 2.
 * Evidence: func_03B718 and func_03A630 receive the position and forward
 *   rows with the camera record D_0024AA40, func_07E6D8 creates an object from
 *   the entry with the hash 0x7FB4A870 found in D_0021B090, and func_07ECC0
 *   starts an animation by index. The names of the object class and of the two
 *   kinds are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B2B90; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1B2B90 */
typedef struct Mat {
    float m[16];
} Mat;

typedef struct Obj {
    Mat mat;
    char pad_40[0x2C];
    unsigned int color;
} Obj;

typedef struct Mod {
    char pad_00[0x24];
    unsigned int hash;
    char pad_28[0x1C];
} Mod;

typedef struct Mgr {
    char pad_00[0x34];
    Mod *mods;
    unsigned int nmods;
} Mgr;

typedef struct Part {
    char pad_00[0x10];
    Obj *obj;
} Part;

typedef struct Source {
    char pad_00[0xB8];
    Mat mat;
    char pad_F8[0xC];
    Obj *cached;
} Source;

typedef struct Task {
    char pad_00[0x45];
    unsigned char kind;
    unsigned char phase;
    char pad_47[0xD];
    Part *part;
    Source *src;
} Task;

typedef struct Cfg {
    char pad_00[0x1C7E];
    char flag;
} Cfg;

typedef struct Ctx {
    char pad_00[0x59C];
    void *w_59C;
    char pad_5A0[0x10];
    short *w_5B0;
} Ctx;

extern Ctx D_0024AA40;
extern Mgr *D_0021B090;
extern Cfg *D_002082AC;

extern void func_03C698(Ctx *c, unsigned int enabled);
extern void func_03B718(float *m);
extern void func_03A630(float *m, Ctx *c);
extern void func_04C4D8(Ctx *c, Obj *o);
extern Obj *func_07E6D8(Mod *mod, unsigned int key, Obj *o, int a);
extern int func_06B888(Ctx *c);
extern void func_03C568(Ctx *c, unsigned int enabled);
extern void func_07ECC0(void *p, unsigned int n, float t);
extern void func_1B3028(int a);
extern void func_1B2E98(Task *t);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->nmods; i++) {
        if (D_0021B090->mods[i].hash == hash)
            return &D_0021B090->mods[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int hash, Obj *o, int a)
{
    Mod *mod = FindMod(hash);

    if (mod == 0)
        return 0;
    return func_07E6D8(mod, hash, o, a);
}

void func_1B2B90(Task *t)
{
    Part *p;
    Source *s;
    Ctx *c;

    c = &D_0024AA40;
    p = t->part;
    s = t->src;
    p->obj->color = 0xFF000000;
    p->obj->mat = s->mat;
    func_03C698(c, 0);
    func_03B718(&p->obj->mat.m[12]);
    func_03A630(&p->obj->mat.m[8], c);
    func_04C4D8(c, p->obj);
    if (s->cached == 0)
        s->cached = Create(0x7FB4A870, p->obj, 0xFF);
    s->cached->mat = p->obj->mat;
    switch (t->kind) {
    case 1:
        if (D_002082AC->flag != 0 && func_06B888(c) == 0) {
            func_03C568(c, 0);
            if (c->w_5B0 != 0)
                *(short *)((char *)c->w_5B0 + 0x74) = 0;
        }
        func_07ECC0(p->obj, 2, 0.0f);
        func_07ECC0(c->w_59C, 0x62, 0.0f);
        func_07ECC0(s->cached, 1, 0.0f);
        break;
    case 2:
        func_07ECC0(p->obj, 1, 0.0f);
        func_07ECC0(c->w_59C, 0x61, 0.0f);
        func_07ECC0(s->cached, 0, 0.0f);
        break;
    }
    func_1B3028(0);
    func_1B2E98(t);
    t->phase = 2;
}
