/* RAC5 role
 * Symbol: func_05C4A0
 * Name: UpdateFirstPersonView
 * Kind: inferred
 * Subsystem: Player / First-person view
 * Confidence: medium
 * Behavior: Per-frame update of the first-person view of a player in a split
 *   screen. It turns the aim vector, places the eye point along a direction,
 *   and when the view is active builds the view frame of the object and of its
 *   second part and queues the drawing of the held items in the view of this
 *   player unless an option bit is set. It then steps two timers and the cube
 *   of one of them, sets or advances an angle by 6 degrees with wrap at pi,
 *   shows or hides the body mesh by a flag, and updates the axes of the
 *   player.
 * Evidence: func_05B8D8 builds the follow camera of an object, func_05C958
 *   draws the items in the hands of the player and func_08BC80 enters it as a
 *   draw callback in slot 26. func_05B858 enables a mesh by its argument, and
 *   func_036C00 projects the direction off the axis. The purpose of the timers
 *   and of the angle is not established.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x05C5D0
 */

/* LEVEL_17.REL:0x05C5D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct G {
    unsigned char pad0[0x60];
    unsigned char b60[4];
    unsigned char pad1[0x90];
    int wF4;
    unsigned char pad2[0x4B0];
    int w5A8;
    unsigned char pad3[0x3B4];
    unsigned long long q960;
    unsigned char pad4[0x470];
    float v1[3];
    unsigned char pad5[0x14];
    float v2[3];
    unsigned char pad6[0x4];
    float v3[3];
    unsigned char pad7[0xD8];
    float v4[3];
    unsigned char pad8[0x4];
    float tEFC;
    unsigned char pad9[0x10];
    unsigned long long flags;
    unsigned char pad10[0x14];
    float fF2C;
    unsigned char pad11[0xC];
    float fF3C;
    unsigned char pad12[0x14];
    float fF54;
    float fF58;
    unsigned char pad13[0x40];
    float fF9C;
    float fFA0;
} G;

extern char D_001C0198[];
extern char D_001B7020[];
extern void func_05B128(G *g, float *v, float a, float b);
extern void func_05B8D8(G *g, int b, char *tab);
extern void func_05C958(int pass, void *player);
extern void func_08BC80(int a, void (*fn)(int pass, void *player), void *context, int b);
extern void func_05B858(G *g, int a);
extern void func_036C00(G *g, unsigned char *p);

void func_05C4A0(G *g, int b)
{
    float t;
    float *pa;
    float *pb;
    float *pc;
    float c;

    func_05B128(g, g->v1, g->fF2C, g->fF3C);
    t = g->tEFC;
    pa = g->v2;
    pb = g->v4;
    pc = g->v3;
    pc[0] = pb[0] + pa[0] * t;
    pc[1] = pb[1] + pa[1] * t;
    pc[2] = pb[2] + pa[2] * t;
    if (((unsigned char)(g->flags >> 1)) & 1) {
        if (b) {
            func_05B8D8(g, b, D_001C0198);
            if (g->w5A8) {
                func_05B8D8(g, g->w5A8, D_001B7020);
            }
            if (!(g->q960 & 0x1000000000000000ULL)) {
                func_08BC80(0x1A, func_05C958, g, g->wF4 - 1);
            }
        }
    }
    c = g->fFA0;
    g->fF58 = g->fF58 - (0.055555556f * STEP);
    g->fF9C = c * c * c;
    g->fFA0 = c - (0.041666668f * STEP);
    if (g->fF58 > 0.0f) {
        g->fF54 = -3.1415927f;
    } else {
        g->fF54 = g->fF54 + (0.10471976548433304f * STEP);
        if (g->fF54 > 3.1415927f) {
            g->fF54 = g->fF54 - 6.2831855f;
        }
    }
    func_05B858(g, (((unsigned char)(g->flags >> 4)) & 1) ^ 1);
    func_036C00(g, g->b60);
}
