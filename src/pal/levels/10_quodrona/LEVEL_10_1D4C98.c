/* RAC5 role
 * Symbol: func_1D4C98
 * Name: UpdateArmorFade
 * Kind: descriptive
 * Subsystem: Player effects / Armor
 * Confidence: high
 * Behavior: Moves the fade toward zero or one by about 0.12 per step. While fading
 *   down, refreshes the linked object immediately and every 25 steps.
 * Evidence: UpdateArmorEffects uses this clamped fade. The upward path stops calling
 *   DrawFadeSparks at full strength.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1D6168
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0x270];
    float f270;
} Scene;

typedef struct {
    char pad0[0x64];
    int f64;
} Obj;

typedef struct {
    Obj *p;
    float f4;
    float f8;
    int fC;
    unsigned char f10;
} Fade;

extern Scene D_0023E540;
extern Fade D_003A2000;

extern float fabsf(float x);
extern void func_1D51C0(int a);
extern void func_156718(Obj *o);
extern Obj *func_1565C0(Scene *s, float f);
extern void func_1D4E30(Scene *s);

static __inline__ unsigned char IsSmall(float x)
{
    if (!(fabsf(x) <= 1e-5f)) {
        return 0;
    }
    return 1;
}

void func_1D4C98(void)
{
    Scene *s = &D_0023E540;
    Fade *g;
    int m;

    if (IsSmall(s->f270)) {
        func_1D51C0(0);
    } else {
        func_1D51C0(1);
    }
    if (D_003A2000.p != 0) {
        if ((D_003A2000.p->f64 & 0xF) == 1) {
            func_156718(D_003A2000.p);
        }
    }
    g = &D_003A2000;
    m = g->fC;
    if (m != 0) {
        if (m == 1) {
            g->f8 -= (0.10000000894069672f * STEP);
            if (g->f8 < 0.0f) {
                g->f8 = 0.0f;
            }
            g->f4 -= 1.0f;
            if (g->f4 <= 0.0f || g->f10 == 0) {
                g->f4 = 25.0f;
                g->f10 = m;
                g->p = func_1565C0(s, 20.0f);
            }
            func_1D4E30(s);
        }
    } else {
        g->f8 += (0.10000000894069672f * STEP);
        if (g->f8 > 1.0f) {
            g->f8 = 1.0f;
        }
        if (g->f8 != 1.0f) {
            func_1D4E30(s);
        }
    }
}
