/* RAC5 role
 * Symbol: func_1DD840
 * Name: UpdateArmorFade
 * Kind: descriptive
 * Subsystem: Player effects / Armor
 * Confidence: high
 * Behavior: Moves the fade toward zero or one by about 0.12 per step. While fading
 *   down, refreshes the linked object immediately and every 25 steps.
 * Evidence: UpdateArmorEffects uses this clamped fade. The upward path stops calling
 *   DrawFadeSparks at full strength.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1DED50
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

extern Scene D_0024AA40;
extern Fade D_003AE2E8;

extern float fabsf(float x);
extern void func_1DDD68(int a);
extern void func_15B150(Obj *o);
extern Obj *func_15AFF8(Scene *s, float f);
extern void func_1DD9D8(Scene *s);

static __inline__ unsigned char IsSmall(float x)
{
    if (!(fabsf(x) <= 1e-5f)) {
        return 0;
    }
    return 1;
}

void func_1DD840(void)
{
    Scene *s = &D_0024AA40;
    Fade *g;
    int m;

    if (IsSmall(s->f270)) {
        func_1DDD68(0);
    } else {
        func_1DDD68(1);
    }
    if (D_003AE2E8.p != 0) {
        if ((D_003AE2E8.p->f64 & 0xF) == 1) {
            func_15B150(D_003AE2E8.p);
        }
    }
    g = &D_003AE2E8;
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
                g->p = func_15AFF8(s, 20.0f);
            }
            func_1DD9D8(s);
        }
    } else {
        g->f8 += (0.10000000894069672f * STEP);
        if (g->f8 > 1.0f) {
            g->f8 = 1.0f;
        }
        if (g->f8 != 1.0f) {
            func_1DD9D8(s);
        }
    }
}
