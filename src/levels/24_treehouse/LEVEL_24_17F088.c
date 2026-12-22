/* RAC5 role
 * Symbol: func_17F088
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
 * Evidence: func_0342E0 and func_0331F8 receive the position and forward
 *   rows with the camera record D_00201040, func_076C50 creates an object from
 *   the entry with the hash 0x7FB4A870 found in D_001D7A10, and func_077238
 *   starts an animation by index. The names of the object class and of the two
 *   kinds are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x17F088; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x17F088 */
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

extern Ctx D_00201040;
extern Mgr *D_001D7A10;
extern Cfg *D_001C4C2C;

extern void func_035170(Ctx *c, unsigned int enabled);
extern void func_0342E0(float *m);
extern void func_0331F8(float *m, Ctx *c);
extern void func_044E90(Ctx *c, Obj *o);
extern Obj *func_076C50(Mod *mod, unsigned int key, Obj *o, int a);
extern int func_0641D0(Ctx *c);
extern void func_035040(Ctx *c, unsigned int enabled);
extern void func_077238(void *p, unsigned int n, float t);
extern void func_17F520(int a);
extern void func_17F390(Task *t);

static __inline__ Mod *FindMod(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001D7A10->nmods; i++) {
        if (D_001D7A10->mods[i].hash == hash)
            return &D_001D7A10->mods[i];
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int hash, Obj *o, int a)
{
    Mod *mod = FindMod(hash);

    if (mod == 0)
        return 0;
    return func_076C50(mod, hash, o, a);
}

void func_17F088(Task *t)
{
    Part *p;
    Source *s;
    Ctx *c;

    c = &D_00201040;
    p = t->part;
    s = t->src;
    p->obj->color = 0xFF000000;
    p->obj->mat = s->mat;
    func_035170(c, 0);
    func_0342E0(&p->obj->mat.m[12]);
    func_0331F8(&p->obj->mat.m[8], c);
    func_044E90(c, p->obj);
    if (s->cached == 0)
        s->cached = Create(0x7FB4A870, p->obj, 0xFF);
    s->cached->mat = p->obj->mat;
    switch (t->kind) {
    case 1:
        if (D_001C4C2C->flag != 0 && func_0641D0(c) == 0) {
            func_035040(c, 0);
            if (c->w_5B0 != 0)
                *(short *)((char *)c->w_5B0 + 0x74) = 0;
        }
        func_077238(p->obj, 2, 0.0f);
        func_077238(c->w_59C, 0x62, 0.0f);
        func_077238(s->cached, 1, 0.0f);
        break;
    case 2:
        func_077238(p->obj, 1, 0.0f);
        func_077238(c->w_59C, 0x61, 0.0f);
        func_077238(s->cached, 0, 0.0f);
        break;
    }
    func_17F520(0);
    func_17F390(t);
    t->phase = 2;
}
