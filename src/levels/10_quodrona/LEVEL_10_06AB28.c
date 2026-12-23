/* RAC5 role
 * Symbol: func_06AB28
 * Name: AttachActorToObject
 * Kind: descriptive
 * Subsystem: Actor / Setup
 * Confidence: medium
 * Behavior: Binds the global actor record to a new object. It clears actor
 *   counters, runs one of two identifier-specific preparations, installs the
 *   actor pointer and three callback slots on the object, copies a default
 *   four-float value, re-seeds the pose and timers, and stores the object as
 *   the current owner.
 * Evidence: The object's hook table at 0x48 receives func_037B30,
 *   func_0387B8, later func_03AF18, and D_0023E540; the last calls copy the
 *   owner transform through func_04A5B0 and select mode 0x34 through
 *   func_069D90. The meaning of the two compared identifiers and of the
 *   callbacks is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x06AB28; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x06AB28 */
typedef struct V4 {
    float x;
    float y;
    float z;
    float w;
} V4;

typedef struct S {
    char b[0x44];
} S;

typedef struct Info {
    char pad00[0x24];
    unsigned int id;
    unsigned char b;
} Info;

typedef struct Self {
    char pad00[0x40];
    Info *info;
} Self;

typedef struct VTab {
    char padDC_[0xDC];
    void (*cbDC)(void *);
    void (*cbE0)(void *);
    void *dataE4;
} VTab;

typedef struct Obj {
    char pad00[0x48];
    VTab *vt;
    char pad4C[0x58 - 0x4C];
    void **slot;
    char pad5C[8];
    int flags;
} Obj;

typedef struct G {
    char pad000[0x102];
    unsigned short h102;
    char pad104[0x168 - 0x104];
    int f168;
    char pad16C[0x3A0 - 0x16C];
    S sub;
    V4 pair;
    char pad3F4[0x59C - 0x3F4];
    Obj *owner;
    char pad5A0[0x5AC - 0x5A0];
    void *target;
    char pad5B0[0x96C - 0x5B0];
    float f96C;
    char pad970[0xDD4 - 0x970];
    int fDD4;
    char padDD8[0xFC8 - 0xDD8];
    int fFC8;
} G;

extern G D_0023E540;
extern V4 D_00242658;
extern const unsigned char D_00216E08;
extern float D_001FDA54;

extern void func_03A580(void *value);
extern void func_03A5C8(void *value);
extern void func_03A620(void *value);
extern void func_03A678(void *value);
extern void func_03A720(void *value);
extern int func_04C148(void *record, float blend, unsigned int index);
extern void func_062388(char *a0);
extern void func_174378(void *);
extern void func_037B30(void *actor);
extern void func_0387B8(void *obj);
extern void func_03AF18(void *obj);
extern void func_089CF0(S *s, unsigned char b1, unsigned char b2);
extern int func_08C100(void *owner, int value);
extern void func_07D188(void *o, float t, unsigned int idx);
extern void func_153A30(float f12, float f13);
extern int func_0277D8(int amount);
extern void func_07CC80(unsigned int value);
extern int func_04A718(char *o, int id, int force);
extern void func_04A5B0(void *o, void *s);
extern void func_038808(char *a0);
extern void func_069D90(char *record, unsigned int mode);
extern void func_069E08(char *object, int first, int second, int third);

static inline void SetHooks(Obj *o, G *g, void (*a)(void *), void (*b)(void *))
{
    *o->slot = g;
    o->vt->cbDC = a;
    o->vt->cbE0 = b;
    o->vt->dataE4 = g;
}

void func_06AB28(Self *self, Obj *obj)
{
    G *g;
    unsigned int id;

    g = &D_0023E540;
    g->fDD4 = 0;
    g->h102 = 0;
    func_03A580((void *)0);
    id = self->info->id;
    if (id == 0x9B5CFBD6) {
        func_04C148(g, 0.0f, 0);
        func_062388((char *)g);
    } else if (id == 0x86E8A1BF) {
        ((void (*)())func_174378)(g->owner);
    }
    SetHooks(obj, g, func_037B30, func_0387B8);
    func_089CF0(&g->sub, D_00216E08, 1);
    func_08C100(g->owner->vt, (int)&g->sub);
    g->pair = D_00242658;
    obj->vt->cbE0 = func_03AF18;
    obj->flags = obj->flags & ~0x20;
    func_03A5C8((void *)1);
    func_03A620((void *)1);
    func_03A678((void *)1);
    func_03A720((void *)1);
    if (g->target != 0) {
        func_07D188(g->target, 0.0f, 0);
    }
    func_153A30(0.2f, 0.6f);
    func_07CC80((unsigned int)func_0277D8);
    func_04A718((char *)g, g->fFC8, 1);
    if (0.0f < D_001FDA54) {
        g->f96C = D_001FDA54;
        D_001FDA54 = -1.0f;
    }
    g->owner = obj;
    func_04A5B0(g, obj);
    func_038808((char *)g);
    g->f168 = 0;
    func_07D188(g->owner, 0.0f, 0);
    func_069D90((char *)g, 0x34);
    func_069E08((char *)g, 0, 0xFFFF, 0x34);
}
