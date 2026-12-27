/* RAC5 role
 * Symbol: func_15DAD8
 * Name: HandleBotFlingerInput
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Within 1.5 units, shows text 0x171F or activates the Bot Flinger and sets a
 *   timer of 18.75.
 * Evidence: UpdateBotFlinger calls this check. Input bit 0x1000 selects activation
 *   after the squared distance test.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x15EE10
 */
typedef struct V {
    float x, y, z;
} V;
typedef struct G {
    char pad0[0x30];
    V p;
} G;
typedef struct O {
    char pad0[0x30];
    V p;
    char pad3C[0x34];
    float f70;
} O;
extern G D_0024C650;
extern int func_08E8B8(int a);
extern int func_06FC18(G *g);
extern void func_08E718(int a);
extern void func_15D640(O *o, int a);
extern void func_160770(O *o, int a);
extern char *func_138860(int a);
extern void func_0BBDB8(int mode, const char *text, const char *secondary,
                        void *arg3);

void func_15DAD8(O *o)
{
    int flags;
    G *g;
    V *a;
    V *b;
    float dx, dy, dz;
    flags = func_08E8B8(2);
    g = &D_0024C650;
    if (func_06FC18(g))
        return;
    a = &g->p;
    b = &o->p;
    dx = o->p.x - g->p.x;
    dy = b->y - a->y;
    dz = b->z - a->z;
    if (dx * dx + dy * dy + dz * dz < 2.25f) {
        if (flags & 0x1000) {
            func_08E718(0x10);
            o->f70 = 18.75f;
            func_15D640(o, 1);
            func_160770(o, 0);
        } else {
            func_0BBDB8(0, func_138860(0x171F), 0, 0);
        }
    }
}
