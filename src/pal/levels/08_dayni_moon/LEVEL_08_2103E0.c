/* RAC5 role
 * Symbol: func_2103E0
 * Name: UpdateArmorFade
 * Kind: descriptive
 * Subsystem: Player effects / Armor
 * Confidence: high
 * Behavior: Moves the fade toward zero or one by about 0.12 per step. While fading
 *   down, refreshes the linked object immediately and every 25 steps.
 * Evidence: UpdateArmorEffects uses this clamped fade. The upward path stops calling
 *   DrawFadeSparks at full strength.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x211950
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

extern Scene D_002843D0;
extern Fade D_003EB488;

extern float fabsf(float x);
extern void func_210908(int a);
extern void func_16AF78(Obj *o);
extern Obj *func_16AE20(Scene *s, float f);
extern void func_210578(Scene *s);

static __inline__ unsigned char IsSmall(float x)
{
    if (!(fabsf(x) <= 1e-5f)) {
        return 0;
    }
    return 1;
}

void func_2103E0(void)
{
    Scene *s = &D_002843D0;
    Fade *g;
    int m;

    if (IsSmall(s->f270)) {
        func_210908(0);
    } else {
        func_210908(1);
    }
    if (D_003EB488.p != 0) {
        if ((D_003EB488.p->f64 & 0xF) == 1) {
            func_16AF78(D_003EB488.p);
        }
    }
    g = &D_003EB488;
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
                g->p = func_16AE20(s, 20.0f);
            }
            func_210578(s);
        }
    } else {
        g->f8 += (0.10000000894069672f * STEP);
        if (g->f8 > 1.0f) {
            g->f8 = 1.0f;
        }
        if (g->f8 != 1.0f) {
            func_210578(s);
        }
    }
}
