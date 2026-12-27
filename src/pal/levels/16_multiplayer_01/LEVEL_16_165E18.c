/* RAC5 role
 * Symbol: func_165E18
 * Name: InitializeTuningBlock
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Installs rates and decay parameters and derives a second value.
 * Evidence: The copy to D_002E53F0 precedes scaling a table entry into D_002E5490.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x167150
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Cfg {
    float f00, f04, f08, f0C, f10, f14, f18, f1C, f20;
    int i24;
    unsigned char b28; char p29[3];
    float f2C, f30, f34, f38, f3C, f40;
    int i44;
    unsigned char b48, b49; char p4A[2];
    float f4C, f50, f54, f58;
    int i5C;
    unsigned char b60; char p61[3];
    float f64, f68, f6C, f70, f74;
    int i78, i7C;
    float f80, f84, f88, f8C, f90;
    unsigned char b94; char p95[3];
    int i98;
    unsigned char b9C; char p9D[3];
} Cfg;
typedef struct Hd { int f0; float f4, f8, fC; } Hd;
extern Hd D_002E53E0;
extern Cfg D_002E53F0;
extern float D_002E5490;
extern float D_001BDFC8[];
extern void *memset(void *, int, unsigned);
extern float powf(float, float);

void func_165E18(int a, int b)
{
    Cfg c;
    Cfg *dst;
    if (b != 0xFFFF) return;
    if (!a) return;
    dst = &D_002E53F0;
    D_002E53E0.f0 = 0;
    D_002E53E0.f4 = 0;
    D_002E53E0.f8 = 0;
    D_002E53E0.fC = 1.0f;
    memset(&c, 0, 0xA0);
    c.f00 = (0.30000001f * (1.0f / 25.0f));
    c.f10 = (0.0099999998f * STEP * STEP);
    c.f04 = (0.20000002f * STEP);
    c.f08 = 0.30000001f;
    c.f0C = 0.6f;
    c.f14 = powf(0.97f, 30.0f * (1.0f / 25));
    c.f18 = 25.0004978f;
    c.f1C = (45.000896f / STEP);
    c.f20 = (6.0001192f / STEP);
    c.i24 = 1;
    c.b28 = 1;
    c.f2C = 0.6f;
    c.f30 = 0.9f;
    c.f34 = (10.000199f / STEP);
    c.f38 = (2.5000498f / STEP);
    c.f3C = 0.15f;
    c.f40 = (0.0049999999f * STEP * STEP);
    c.i44 = 2;
    c.b48 = 1;
    c.b49 = 1;
    c.f4C = (0.20000002f * STEP);
    c.f50 = 1.0f;
    c.f54 = 0.2f;
    c.f58 = 0.5f;
    c.i5C = 3;
    c.b60 = 1;
    c.f64 = (0.6f * (1.0f / 25.0f));
    c.f68 = 0.0960000008f;
    c.f6C = 0.30000001f;
    c.f70 = 25.0004978f;
    c.f74 = (20.000399f / STEP);
    c.i78 = 0x80606060;
    c.i7C = 6;
    c.f84 = 0.7f;
    c.f88 = (0.40000004f * STEP);
    c.f8C = 6.25012445f;
    c.f90 = 2.91672468f;
    c.b94 = 1;
    c.i98 = 20;
    c.b9C = 1;
    *dst = c;
    D_002E5490 = D_001BDFC8[1] * 0.8f;
}
