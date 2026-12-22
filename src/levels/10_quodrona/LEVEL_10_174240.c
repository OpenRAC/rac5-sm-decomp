/* RAC5 role
 * Symbol: func_174240
 * Name: AttachObjectContext
 * Kind: descriptive
 * Subsystem: Object setup / Component context
 * Confidence: medium
 * Behavior: Finds a table entry by a fixed key and publishes its word. Links
 *   the object, its context and the supplied pose object, sets two halfwords
 *   to 0x39 and two floats to 100, starts pose entry 0x60 and runs three
 *   component setup calls.
 * Evidence: func_172ED8 installs nine component tables and func_174188
 *   resets the object. func_07D188 sets a pose entry. The entry returned by
 *   the lookup is read without a null check.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x174240; one complete USA placement
 */

/* LEVEL_10.REL:0x174240 */
struct Ent174240 {
    char pad00[0x0C];
    int wC;
    char pad10[0x14];
    unsigned int key;
    char pad28[0x1C];
};

struct Tab174240 {
    char pad00[0x34];
    struct Ent174240 *ents;
    unsigned int count;
};

struct Sub174240 {
    char pad000[0x100];
    short h100;
    short h102;
    char pad104[0x868];
    float f96C;
    float f970;
    char pad974[0x460];
    int wDD4;
};

struct Obj174240;

struct Link174240 {
    struct Obj174240 *owner;
    struct Sub174240 *sub;
};

struct P174240 {
    char pad00[0x64];
    int flags64;
    char pad68[0x0C];
    unsigned short h74;
};

struct Ctx174240 {
    char pad00[0x50];
    struct Link174240 link;
    char pad58[0x1C8];
    struct P174240 *p220;
    unsigned short h224;
};

struct Obj174240 {
    char pad00[0x58];
    struct Ctx174240 *ctx;
    char pad5C[0x08];
    int flags64;
    char pad68[0x10];
    int w78;
};

extern struct Tab174240 *D_0020F9F0;
extern int D_0021060C[1];
extern char D_0022A5F0[];

extern void func_07D188(struct P174240 *p, float t, unsigned int idx);
extern void func_172ED8(struct Link174240 *l);
extern void func_1733D0(struct Link174240 *l);
extern void func_174188(struct Link174240 *l);

static __inline__ struct Ent174240 *Find174240(void)
{
    struct Ent174240 *e;
    unsigned int i;
    unsigned int key;

    key = 0x60B1D326;
    for (i = 0; i < D_0020F9F0->count; i++) {
        e = &D_0020F9F0->ents[i];
        if (e->key == key) {
            return e;
        }
    }
    return 0;
}

void func_174240(struct Obj174240 *o, struct P174240 *p)
{
    struct Ent174240 *e;
    struct Ctx174240 *c;
    struct Link174240 *l;
    struct Sub174240 *sub;

    e = Find174240();
    D_0021060C[0] = e->wC;
    c = o->ctx;
    c->p220 = p;
    l = &c->link;
    c->h224 = p->h74;
    p->h74 = 0;
    sub = l->sub;
    l->owner = o;
    o->flags64 &= ~0x20;
    l->owner->w78 = (l->owner->w78 & ~0xF0000) | 0x20000;
    sub->h100 = sub->h102 = 0x39;
    sub->wDD4 = (int)D_0022A5F0;
    sub->f970 = sub->f96C = 100.0f;
    func_07D188(p, 0.0f, 0x60);
    p->flags64 &= ~0x20;
    func_172ED8(l);
    func_1733D0(l);
    func_174188(l);
}
