/* RAC5 role
 * Symbol: func_147048
 * Name: ResetTuningTable
 * Kind: inferred
 * Subsystem: Level state
 * Confidence: medium
 * Behavior: Resets global state and builds a table of tuning values.
 * Evidence: The record includes a powf decay term and multiple durations.
 *   Field meanings are inferred.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x148350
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
    int i60;
    float f64, f68, f6C, f70, f74;
    int i78;
    int i7C;
    int i80;
    float f84, f88, f8C, f90;
    unsigned char b94;
    int i98;
    int i9C;
} Cfg;

extern Head D_0039ADE8;
extern Cfg D_0039ADF8;
extern void *memset(void *p, int v, unsigned n);
extern float powf(float x, float y);

void func_147048(int a, int b)
{
    if (b == 0xFFFF && a) {
        Cfg c;
        Cfg *dst = &D_0039ADF8;
        D_0039ADE8.a = 0;
        D_0039ADE8.b = 0;
        D_0039ADE8.c = 0;
        D_0039ADE8.d = 1.0f;
        memset(&c, 0, sizeof(c));
        c.f00 = 0.012f;
        c.f04 = (0.20000001788139343f * STEP);
        c.f08 = 0.20000000298023224f;
        c.f0C = 0.5f;
        c.f10 = (0.004999999888241291f * STEP * STEP);
        c.f14 = powf(0.9700000286102295f, (30.0f * (1.0f / 25)));
        c.f18 = 16.667f;
        c.f1C = 25.000498f;
        c.f20 = (6.000119209289551f / STEP);
        c.i24 = 1;
        c.b28 = 1;
        c.f2C = 0.5f;
        c.f30 = 0.699999988079071f;
        c.f34 = 6.2501245f;
        c.f38 = (1.5000298023223877f / STEP);
        c.f3C = 0.15000000596046448f;
        c.f40 = (0.004999999888241291f * STEP * STEP);
        c.i44 = 3;
        c.b48 = 1;
        c.b49 = 1;
        c.f4C = (0.20000001788139343f * STEP);
        c.f50 = 1.0f;
        c.f54 = 0.20000000298023224f;
        c.f58 = 0.5f;
        c.i5C = 3;
        c.f64 = 0.024f;
        c.f68 = 0.096f;
        c.f6C = 0.30000001192092896f;
        c.f70 = 25.000498f;
        c.f74 = 16.667f;
        c.i78 = 0x80606060;
        c.i7C = 6;
        c.f84 = 0.699999988079071f;
        c.f88 = 0.4000000059604645f;
        c.f8C = (5.0000996589660645f / STEP);
        c.f90 = (2.5000498294830322f / STEP);
        c.b94 = 1;
        c.i98 = 10;
        *dst = c;
    }
}
