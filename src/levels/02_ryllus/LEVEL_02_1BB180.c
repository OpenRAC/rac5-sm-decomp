/* RAC5 role
 * Symbol: func_1BB180
 * Name: UpdateShipApproach
 * Kind: descriptive
 * Subsystem: Player / Ship sequence
 * Confidence: medium
 * Behavior: Runs the first phase of the ship sequence. While the player is
 *   within 8 units of the ship it shows a text, and a press of the button
 *   starts the sequence. It then installs the callback that draws the shadow
 *   of the ship or activates the object that takes over the view, starts the
 *   sound thread and changes the state of the player. Returns 1 as long as the
 *   sequence has not started, otherwise 0. The frame time is not read.
 * Evidence: func_017530 tilts the ship toward the player, func_138860 looks
 *   up the text 0x24B, func_08E8B8 reads the pad and func_1BA3E8 updates the
 *   rows of the shadow transform. LEVEL_01:0x1A0298, the update of the ship
 *   animation, calls it for its first phase. The exact purpose of the states
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BB180; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1BB180 */
typedef struct Inner {
    char pad0[0x48];
    struct Hook *p48;
} Inner;

typedef struct Hook {
    char pad[0xDC];
    void (*cb)(void *object);
} Hook;

typedef struct Ent {
    char pad0[0x10];
    struct Node *node;
    char pad1[0x54];
    float f68;
    float f6c;
    float f70;
    float f74;
    float f78;
    float f7c;
    float f80;
    float f84;
    float f88;
} Ent;

typedef struct Node {
    char pad0[0x30];
    float pos[3];
    char pad1[0x0C];
    Hook *p48;
} Node;

typedef struct St {
    char pad0[0x2A];
    unsigned char b2a;
    char pad1[0x23];
    unsigned char b4e;
    char pad2[0x69];
    char blk_b8[0x40];
    char blk_f8[0x10];
    unsigned char b108;
    unsigned char b109;
    unsigned char b10a;
} St;

typedef struct Obj {
    char pad0[0x45];
    unsigned char state;
    char pad1[0xE];
    Ent *ent;
    St *st;
} Obj;

typedef struct Glob {
    char pad0[0x30];
    float pos[3];
    char pad1[0xC4];
    short h100;
} Glob;

extern Glob D_0024C650;
extern unsigned char g_bRenderPlayerShadow;
extern void SND_StartSoundThread__Fv(void);
extern void func_017530(Node *a, char *b, Node *c, char *d, float f0, float f1, float f2, float f3,
                        float f4, float f5, float f6, float f7, float f8);
extern void func_0BBD10(void *value);
extern char *func_138860(int a);
extern void func_0BBDB8(int mode, const char *text, const char *secondary,
                        void *arg3);
extern int func_08E8B8(int a);
extern long long func_0ADC40(void);
extern void func_08E718(int a);
extern void func_1BB980(Obj *o);
extern void func_1BB3B0(Obj *o);
extern void func_1BA3E8(void *object);
extern void func_06FAD8(Glob *g, int a);
extern void func_024528(Glob *g, int a);
extern void func_02A870(void);

static inline void vsub(float *d, float *a, float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

static inline float vlen2(float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

int func_1BB180(Obj *o, float step)
{
    Ent *e = o->ent;
    St *s = o->st;
    Glob *g = &D_0024C650;
    float d[3];

    switch (o->state) {
    case 0:
        func_017530(e->node, s->blk_b8, e->node, s->blk_f8, e->f68, e->f6c, e->f70, e->f74, e->f78,
                    e->f7c, e->f80, e->f84, e->f88);
        vsub(d, g->pos, e->node->pos);
        if (vlen2(d) <= 64.0f) {
            if (s->b4e) {
                func_0BBD10(0);
                s->b4e = 0;
            }
            func_0BBDB8(0, func_138860(0x24B), 0, 0);
            if (!(func_08E8B8(2) & 0x1000))
                return 1;
            if (func_0ADC40())
                return 1;
            o->state = 2;
            func_08E718(0x8000);
            s->b109 = 0;
            return 0;
        }
        s->b4e = 1;
        return 1;
    case 1:
        g_bRenderPlayerShadow = 0;
        e->node->p48->cb = func_1BA3E8;
        func_1BB980(o);
        break;
    case 2:
        func_1BB3B0(o);
        break;
    }
    SND_StartSoundThread__Fv();
    s->b109 = 0;
    s->b2a = 0;
    if (g->h100 == 0x23)
        func_06FAD8(g, 0);
    func_024528(g, 1);
    if (s->b10a)
        s->b108 = 1;
    else
        s->b108 = 2;
    func_02A870();
    return 0;
}
