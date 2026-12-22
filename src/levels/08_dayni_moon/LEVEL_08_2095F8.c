/* RAC5 role
 * Symbol: func_2095F8
 * Name: UpdateHeldObjectEffects
 * Kind: inferred
 * Subsystem: Gadget / Animation and effects
 * Confidence: medium
 * Behavior: Counts ticks and drives the animation state of an object held by
 *   an actor. When it is switched on and not busy, it stops the running
 *   sounds, and with a target it plays animation 3 on the actor, stores the
 *   target and returns 1; without one it starts a one-shot effect. Otherwise
 *   it refreshes the animation and starts or stops the attached effect
 *   according to the current state. All other paths return 0.
 * Evidence: func_035958 selects the animation from the tuning record
 *   D_00278B28, func_088AA8 stops the positional sounds stored in the object
 *   and func_084C98 plays an animation with the blend time of that record. The
 *   effect slots D_003EB344, D_003EB350 and D_003EB354 and the kind of object
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x2095F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x2095F8 */
typedef struct Cfg {
    char pad[0x14];
    float a, b, c, d;
} Cfg;

typedef struct Def {
    char pad[0xC];
    float blend;
    unsigned char kind;
} Def;

typedef struct Info {
    char pad[0x40];
    unsigned int flags;
} Info;

typedef struct Cls {
    char pad[0x10];
    Info *info;
} Cls;

typedef struct B {
    char pad0[0x40];
    Cls *cls;
    char pad1[0x46 - 0x44];
    unsigned char mode;
} B;

typedef struct A {
    char pad0[0x7C];
    int busy;
    int link;
    void *h84;
    void *h88;
    int h8C;
    float alpha;
    char pad1[0xA4 - 0x94];
    float x;
    char pad2[0xC0 - 0xA8];
    float y;
    char pad3[0xCC - 0xC4];
    int ticks;
    unsigned char kind;
    unsigned char state;
} A;

extern const Def D_00278B28;
extern const float D_00278B40[];
extern Cfg *D_003EB344;
extern Cfg *D_003EB350;
extern Cfg *D_003EB354;

extern int func_084A40(B *b, int x);
extern void func_035958(A *a, B *b, unsigned char *st, const float *scale, const Def *def);
extern void func_088AA8(void *h);
extern void func_084C98(B *b, int a, int c, int d, float f0, float f1);
extern void func_088940(B *b, Cfg *c, void *out, int a, int d, int e, int f, int g, float f0, float f1, float f2, float f3);

static __inline__ void StartEffect(B *b, Cfg *c, void *out)
{
    if (c != 0)
        func_088940(b, c, out, 0, 0, 0, 0, 1, c->a, c->b, c->c, c->d);
}

int func_2095F8(A *a, B *b, int u0, int u1, int on, int arg)
{
    a->ticks++;
    if (a->state == 3) {
        if (func_084A40(b, 0) != 0)
            func_035958(a, b, &a->state, D_00278B40, &D_00278B28);
        return 0;
    }
    if (on != 0 && a->busy == 0) {
        if (a->h84) {
            func_088AA8(a->h84);
            a->h84 = 0;
        }
        a->kind = 2;
        func_088AA8(a->h88);
        if (arg != 0) {
            a->alpha = 255.0f;
            a->y += 0.75f;
            a->x += 0.75f;
            a->state = 3;
            func_084C98(b, 3, 0, 1, D_00278B28.blend, 0.0f);
            a->link = arg;
            b->mode = 2;
            return 1;
        }
        b->mode = 1;
        StartEffect(b, D_003EB344, 0);
    } else {
        func_035958(a, b, &a->state, D_00278B40, &D_00278B28);
        if (a->state == D_00278B28.kind) {
            if (a->h8C == 0) {
                if (b->cls->info->flags & 1)
                    StartEffect(b, D_003EB350, &a->h8C);
                else
                    StartEffect(b, D_003EB354, &a->h8C);
            }
        } else if (a->h8C != 0) {
            func_088AA8((void *)a->h8C);
        }
    }
    return 0;
}
