/* RAC5 role
 * Symbol: func_16ADD0
 * Name: InitTwoTuningTables
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set,
 *   rebuilds two global tuning tables from constant initializers, their decay factors
 *   for a step of 1/25 s.
 * Evidence: The body holds two record initializers, each with powf(0.97, 30/25). The
 *   effects that read the tables are not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x16C1B0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int z0;
    int z4;
    int z8;
    float one;
} Head;

typedef struct {
    float f00, f04, f08, f0C, f10, f14, f18, f1C, f20;
    int i24;
    unsigned char b28;
    float f2C, f30, f34, f38, f3C;
    float f40;
    int i44;
    unsigned char b48, b49;
    float f4C, f50, f54, f58;
    int i5C;
    unsigned char b60;
    float f64, f68, f6C, f70, f74;
    unsigned c78;
    int i7C;
    unsigned char b80;
    float f84, f88, f8C, f90;
    unsigned char b94;
    int i98;
    unsigned char b9C;
} CfgA;

extern Head D_002D6C18;
extern CfgA D_002D6C28;
extern CfgA D_002D6CC8;
extern float powf(float, float);

void func_16ADD0(int a, int b)
{
    if (b == 0xFFFF && a != 0) {
        D_002D6C18.z0 = 0;
        D_002D6C18.z4 = 0;
        D_002D6C18.z8 = 0;
        D_002D6C18.one = 1.0f;
        {
            D_002D6C28 = (CfgA){
                f00: (0.10000000894069672f * STEP),
                f04: (0.40000003576278687f * STEP),
                f08: 0.699999988079071f,
                f0C: 1.0f,
                f10: (0.009999999776482582f * STEP * STEP),
                f14: powf(0.9700000286102295f, STEP),
                f18: 25.000498f,
                f1C: (45.00089645385742f / STEP),
                f20: (6.000119209289551f / STEP),
                i24: 1,
                b28: 1,
                f2C: 4.0f,
                f30: 5.5f,
                f34: (17.500349044799805f / STEP),
                f38: (5.0000996589660645f / STEP),
                f3C: 0.15000000596046448f,
                f40: (0.009999999776482582f * STEP * STEP),
                i44: 2,
                b48: 1,
                b49: 1,
                f4C: (0.20000001788139343f * STEP),
                f50: 1.0f,
                f54: 0.20000000298023224f,
                f58: 0.5f,
                i5C: 3,
                b60: 1,
                f64: 0.024f,
                f68: 0.192f,
                f6C: 0.30000001192092896f,
                f70: 25.000498f,
                f74: 16.667f,
                c78: 0x80606060,
                i7C: 6,
                f84: 0.699999988079071f,
                f88: 0.4000000059604645f,
                f8C: (5.0000996589660645f / STEP),
                f90: (2.5000498294830322f / STEP),
                b94: 1,
                i98: 30,
                b9C: 1
            };
        }
        {
            D_002D6CC8 = (CfgA){
                f00: (0.10000000894069672f * STEP),
                f04: (0.40000003576278687f * STEP),
                f08: 0.699999988079071f,
                f0C: 1.0f,
                f10: (0.009999999776482582f * STEP * STEP),
                f14: powf(0.9700000286102295f, STEP),
                f18: 25.000498f,
                f1C: (45.00089645385742f / STEP),
                f20: (6.000119209289551f / STEP),
                i24: 1,
                b28: 1,
                f2C: 12.0f,
                f30: 12.899999618530273f,
                f34: (17.500349044799805f / STEP),
                f38: (5.0000996589660645f / STEP),
                f3C: 0.15000000596046448f,
                f40: (0.009999999776482582f * STEP * STEP),
                i44: 2,
                b48: 1,
                b49: 1,
                f4C: (0.20000001788139343f * STEP),
                f50: 1.0f,
                f54: 0.20000000298023224f,
                f58: 0.5f,
                i5C: 3,
                b60: 1,
                f64: 0.024f,
                f68: 0.096f,
                f6C: 0.30000001192092896f,
                f70: 25.000498f,
                f74: 16.667f,
                c78: 0x80606060,
                i7C: 6,
                f84: 0.699999988079071f,
                f88: 0.4000000059604645f,
                f8C: (5.0000996589660645f / STEP),
                f90: (2.5000498294830322f / STEP),
                b94: 1,
                i98: 30,
                b9C: 1
            };
        }
    }
}
