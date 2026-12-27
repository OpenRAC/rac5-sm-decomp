/* RAC5 role
 * Symbol: func_1AC0A0
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets global defaults for a nonzero request with priority 0xFFFF.
 *   Scales decay for 25 frames per second.
 * Evidence: The initializer uses powf and writes D_003B20C0. The effect name
 *   and some field meanings are unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1AD5D8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { int a, b, c; float d; } Head;
typedef struct {
    float f00, f04, f08, f0C, f10, f14, f18, f1C, f20;
    int i24;
    unsigned char b28;
    float f2C, f30, f34, f38, f3C, f40;
    int i44;
    unsigned char b48, b49;
    float f4C, f50, f54, f58;
    int i5C;
    unsigned char b60;
    float f64, f68, f6C, f70, f74;
    int i78;
    int i7C;
    unsigned char b80;
    float f84, f88, f8C, f90;
    int i94;
    int i98;
    int i9C;
} Cfg;

extern Head D_003B20B0;
extern Cfg D_003B20C0;
extern void *memset(void *p, int v, unsigned n);
extern float powf(float x, float y);

void func_1AC0A0(int a, int b)
{
    if (b == 0xFFFF && a) {
        Cfg c;
        Cfg *dst = &D_003B20C0;
        D_003B20B0.a = 0;
        D_003B20B0.b = 0;
        D_003B20B0.c = 0;
        D_003B20B0.d = 1.0f;
        memset(&c, 0, sizeof(c));
        c.f00 = 0.012f;
        c.f04 = (0.20000001788139343f * STEP);
        c.f08 = 0.30000001192092896f;
        c.f0C = 0.6000000238418579f;
        c.f10 = (0.004999999888241291f * STEP * STEP);
        c.f14 = powf(0.9700000286102295f, 30.0f * (1.0f / 25));
        c.f18 = 25.000498f;
        c.f1C = (45.00089645385742f / STEP);
        c.f20 = (6.000119209289551f / STEP);
        c.i24 = 3;
        c.b28 = 1;
        c.f2C = 2.0f;
        c.f30 = 3.0f;
        c.f34 = 8.3335f;
        c.f38 = (2.5000498294830322f / STEP);
        c.f3C = 0.15f;
        c.f40 = (0.004999999888241291f * STEP * STEP);
        c.i44 = 2;
        c.b48 = 1;
        c.b49 = 1;
        c.f4C = 0.18f;
        c.f50 = 1.0f;
        c.f54 = 0.20000000298023224f;
        c.f58 = 0.5f;
        c.i5C = 1;
        c.b60 = 1;
        c.f64 = 0.024f;
        c.f68 = 0.096f;
        c.f6C = 0.20000000298023224f;
        c.f70 = 25.000498f;
        c.f74 = 16.667f;
        c.i78 = 0x80606060;
        c.i7C = 3;
        c.b80 = 1;
        c.f84 = 0.699999988079071f;
        c.f88 = 0.4000000059604645f;
        c.f8C = (5.0000996589660645f / STEP);
        c.f90 = (2.5000498294830322f / STEP);
        c.i98 = 20;
        *dst = c;
    }
}
