/* RAC5 role
 * Symbol: func_115720
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets global defaults for a nonzero request with priority 0xFFFF.
 *   Scales decay for 25 frames per second.
 * Evidence: The initializer uses powf and writes D_002E7420. The effect name
 *   and some field meanings are unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x116988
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

extern Small D_002E7420;
extern char D_002E7430[];
extern float powf(float x, float y);
extern void *memset(void *p, int c, unsigned int n);
extern void *memcpy(void *d, const void *s, unsigned int n);

void func_115720(int a, int b)
{
    Big t;
    Big *dst;

    if (b == 0xFFFF && a != 0) {
        D_002E7420.a = 0;
        D_002E7420.b = 0;
        D_002E7420.c = 0;
        D_002E7420.d = 1.0f;
        dst = (Big *)D_002E7430;
        memset(&t, 0, sizeof(Big));
        t.f00 = (0.0055555562f * STEP * STEP);
        t.f04 = powf(0.9f, 30.0f * (1.0f / 25));
        t.f08 = 0.2f;
        t.f0C = 0.48f;
        t.f10 = (0.6f * STEP);
        t.f14 = 0.3f;
        t.f18 = 0.35f;
        t.f1C = 0.65f;
        t.f20 = 0.8f;
        t.f28 = 1.15f;
        t.f30 = 25.0f;
        t.f34 = 12.5f;
        t.f38 = 25.0f;
        t.f3C = 0.95f;
        t.w40 = 0x8040FFA0;
        t.w44 = 0x80462EAD;
        t.w48 = 50;
        t.w4C = 50;
        *dst = t;
    }
}
