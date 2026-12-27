/* RAC5 role
 * Symbol: func_19A380
 * Name: InitializeEffectDefaults
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Writes a default effect record after clearing the header.
 * Evidence: The record includes a powf result and the final store copies the entire configuration.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x19B7E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float f00, f04, f08, f0C, f10, f14, f18, f1C, f20;
    int w24;
    unsigned char b28;
    float f2C, f30, f34, f38, f3C, f40;
    int w44;
    unsigned char b48, b49;
    float f4C, f50, f54, f58;
    int w5C;
    unsigned char b60;
    float f64, f68, f6C, f70, f74;
    int w78, w7C;
    unsigned char b80;
    float f84, f88, f8C, f90, f94;
    int w98, w9C;
} Cfg;

typedef struct {
    int w0, w4, w8;
    float wC;
} Hdr;

extern Hdr D_003AC570;
extern Cfg D_003AC580;
extern float powf(float x, float y);
extern void *memset(void *, int, unsigned int);

void func_19A380(int a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        Cfg c;
        Cfg *dst = &D_003AC580;

        D_003AC570.w0 = 0;
        D_003AC570.w4 = 0;
        D_003AC570.w8 = 0;
        D_003AC570.wC = 1.0f;
        memset(&c, 0, sizeof(Cfg));
        c.f00 = (0.30000001192092896f * (1.0f / 25.0f));
        c.f04 = (0.20000001788139343f * STEP);
        c.f08 = 0.30000001192092896f;
        c.f0C = 0.6000000238418579f;
        c.f10 = (0.004999999888241291f * STEP * STEP);
        c.f14 = powf(0.9700000286102295f, 30.0f * (1.0f / 25));
        c.f18 = 25.0004978f;
        c.f1C = (45.00089645385742f / STEP);
        c.f20 = (6.000119209289551f / STEP);
        c.w24 = 1;
        c.b28 = 1;
        c.f2C = 4.0f;
        c.f30 = 5.0f;
        c.f34 = (10.000199317932129f / STEP);
        c.f38 = (2.5000498294830322f / STEP);
        c.f40 = (0.004999999888241291f * STEP * STEP);
        c.w44 = 2;
        c.b48 = 1;
        c.b49 = 1;
        c.f4C = (0.20000001788139343f * STEP);
        c.f50 = 1.0f;
        c.f54 = 0.20000000298023224f;
        c.f58 = 0.5f;
        c.w5C = 3;
        c.b60 = 1;
        c.f64 = (0.6000000238418579f * (1.0f / 25.0f));
        c.f68 = 0.0960000008f;
        c.f6C = 0.5f;
        c.f70 = 25.0004978f;
        c.f74 = (20.000398635864258f / STEP);
        c.w78 = 0x80606060;
        c.w7C = 3;
        c.b80 = 1;
        c.f84 = 0.699999988079071f;
        c.f88 = 0.4000000059604645f;
        c.f8C = 0.0010000000474974513f;
        c.f90 = (2.5000498294830322f / STEP);
        c.w98 = 20;
        *dst = c;
    }
}
