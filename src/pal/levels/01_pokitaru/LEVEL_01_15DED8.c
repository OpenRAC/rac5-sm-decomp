/* RAC5 role
 * Symbol: func_15DED8
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_003939E8 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x15F1F8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Big {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    int w40;
    int w44;
    int w48;
    int w4C;
} Big;

typedef struct Small {
    int a;
    int b;
    int c;
    float d;
} Small;

extern Small D_003939E8;
extern char D_003939F8[];
extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);

void func_15DED8(int a, int b)
{
    Big t;
    Big *dst;

    if (b == 0xFFFF && a != 0) {
        D_003939E8.a = 0;
        D_003939E8.b = 0;
        D_003939E8.c = 0;
        D_003939E8.d = 1.0f;
        dst = (Big *)D_003939F8;
        memset(&t, 0, sizeof(Big));
        t.f00 = (0.011111112f * STEP * STEP);
        t.f04 = powf(0.97f, 30.0f * (1.0f / 25.0f));
        t.f08 = 0.4f;
        t.f0C = (1.0f / 25.0f);
        t.f10 = 0.08f;
        t.f14 = 0.3f;
        t.f18 = 0.4f;
        t.f1C = 0.8f;
        t.f20 = 1.0f;
        t.f28 = 0.18f;
        t.f30 = 2.5f;
        t.f34 = 12.5f;
        t.f38 = 25.0f;
        t.f3C = 0.25f;
        t.w40 = 0xFF42FF42;
        t.w44 = 0xFF768E2D;
        t.w48 = 8;
        t.w4C = 12;
        *dst = t;
    }
}
