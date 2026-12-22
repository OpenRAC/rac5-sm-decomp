/* RAC5 role
 * Symbol: func_1784E0
 * Name: SetScreenTintState
 * Kind: descriptive
 * Subsystem: Rendering / Screen tint
 * Confidence: medium
 * Behavior: Enters one of four states of an object that tints the screen.
 *   States 0 and 1 set a timer to 1800, mix the two colors of the object fully
 *   to one side or the other, set the drawing masks, load the global color
 *   multiplier and optionally start an effect. States 2 and 3 save the current
 *   color multiplier, set the timer to 1 and update every enabled entry of one
 *   or two linked lists. The new state is stored in the object.
 * Evidence: The global g_RENDEREFFECT_COLORMUL_Color is written from
 *   D_0026A5A4 or D_0026A594 and saved by the last two states; func_199740,
 *   func_1C0BB0 and func_1E7F20 are applied to 0x80-byte entries whose first
 *   flag is set. The owner of the state object and the purpose of the timer
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1784E0; one complete USA placement
 */

/* LEVEL_08.REL:0x1784E0 */
typedef struct {
    char pad0[0x64];
    unsigned flags;
    char pad68[0x18];
} Ent;

typedef struct {
    char pad0[0xC];
    Ent *base;
    char pad10[0x20];
    int count;
} List;

typedef struct {
    char pad0[0xC];
    unsigned char c[3];
    char pad0F[9];
    unsigned char d[3];
} Color;

typedef struct {
    char pad0[0x54];
    Color *color;
} Inner;

typedef struct {
    char pad0[4];
    Inner *inner;
    int f8;
    int fC;
    unsigned char s[3];
} Src;

typedef struct {
    int color;
    List *l4;
    List *l8;
    List *lC;
    float t;
    char pad14[3];
    unsigned char e[3];
    unsigned char flag;
} Dst;

typedef struct {
    char pad0[0x45];
    unsigned char state;
    unsigned char f46;
    char pad47[0xD];
    Src *src;
    Dst *dst;
    char pad5C[0x14];
    float f70;
} Obj;

extern unsigned g_RENDEREFFECT_COLORMUL_Color;
extern unsigned D_0026A5A4;
extern unsigned D_0026A594;

extern void func_017BB0(int a, unsigned b);
extern void func_017B90(int a, int b);
extern void func_1AD3F0(int a);
extern void func_1C0BB0(Ent *e);
extern void func_1E7F20(Ent *e);
extern void func_199740(Ent *e);

static inline unsigned char LerpByte(int from, int to, float t)
{
    return (int)((to - from) * t) + from;
}

static inline void BlendColor(Obj *o, float t)
{
    Src *a = o->src;
    Dst *b = o->dst;
    Color *q = a->inner->color;

    q->d[0] = q->c[0] = LerpByte(a->s[0], b->e[0], t);
    q->d[1] = q->c[1] = LerpByte(a->s[1], b->e[1], t);
    q->d[2] = q->c[2] = LerpByte(a->s[2], b->e[2], t);
}

void func_1784E0(Obj *o, unsigned state)
{
    Src *s;
    Dst *d;
    Ent *e;
    Ent *end;

    s = o->src;
    d = o->dst;
    switch (state) {
    case 0:
        o->f70 = 1800.0f;
        d->t = 1.0f;
        BlendColor(o, 1.0f);
        func_017BB0(1, 0xFFFFFFFF);
        g_RENDEREFFECT_COLORMUL_Color = D_0026A5A4;
        if (d->flag != 0) {
            func_1AD3F0(s->f8);
        }
        break;
    case 1:
        o->f70 = 1800.0f;
        d->t = 0.0f;
        BlendColor(o, d->t);
        func_017BB0(1, 0xFFFFFF);
        func_017B90(0, 2);
        g_RENDEREFFECT_COLORMUL_Color = D_0026A594;
        if (d->flag != 0) {
            func_1AD3F0(s->fC);
        }
        break;
    case 3:
        d->color = g_RENDEREFFECT_COLORMUL_Color;
        func_017B90(2, 2);
        o->f70 = 1.0f;
        o->f46 = 0;
        end = d->l8->base + d->l8->count;
        for (e = d->l8->base; e != end; e++) {
            if (e->flags & 1) {
                func_1C0BB0(e);
            }
        }
        end = d->lC->base + d->lC->count;
        for (e = d->lC->base; e != end; e++) {
            if (e->flags & 1) {
                func_1E7F20(e);
            }
        }
        break;
    case 2:
        d->color = g_RENDEREFFECT_COLORMUL_Color;
        o->f70 = 1.0f;
        o->f46 = 0;
        end = d->l4->base + d->l4->count;
        for (e = d->l4->base; e != end; e++) {
            if (e->flags & 1) {
                func_199740(e);
            }
        }
        break;
    }
    o->state = state;
}
