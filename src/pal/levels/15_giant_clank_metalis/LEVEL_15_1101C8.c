/* RAC5 role
 * Symbol: func_1101C8
 * Name: InitTurretSetupTables
 * Kind: descriptive
 * Subsystem: Giant Clank / Turrets
 * Confidence: medium
 * Behavior: Start-up initialization of one module. When called with a set
 *   first argument and priority 0xFFFF it stores an identity rotation, the
 *   damping factor of the turret spring, the setup record of one turret type
 *   and the shapes of its three gun mounts, with their bones, angle limits,
 *   muzzle place and spring constants. It counts the mounts down while it
 *   writes them; nothing reads the count.
 * Evidence: LEVEL_15:0x110B00 calls it with 1 and 0xFFFF only, the form of a
 *   static initializer. LEVEL_15:0x10D968, the update of the turrets, hands
 *   the three 0xCC-byte records of D_002EFB80 to the mount functions and
 *   D_002EFA40 to its spring, and LEVEL_15:0x12F460 registers D_002EFA48 as
 *   the setup of the type. The names of members that no known function reads
 *   keep their offsets.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x111498
 */

/* LEVEL_15.REL:0x111498 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float m0;
    int m1;
    float m2;
    int m3;
    float m4;
    float m5;
    int m6;
    float m7;
    float m8;
    int m9;
    int m10;
    float m11;
    int m12;
    int m13;
    float m14;
} EffectAPart0;
typedef struct {
    int f00;
    float f04;
    int f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    int f30;
    float f34;
    float f38;
    float f3C;
    EffectAPart0 g40;
    float f7C;
    float f80;
    float f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    float f98;
    float f9C;
    float fA0;
    float fA4;
    float fA8;
    float fAC;
    float fB0;
    float fB4;
    float fB8;
    float fBC;
    float fC0;
    float fC4;
    float fC8;
    float fCC;
    float fD0;
    float fD4;
    float fD8;
    float fDC;
    float fE0;
    float fE4;
    float fE8;
    int fEC;
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    int f100;
    int f104;
    int f108;
    int f10C;
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    int f124;
    int f128;
    int f12C;
    int f130;
    int f134;
} EffectA;
typedef struct {
    int m0;
    int m1;
    int m2;
    int m3;
} EffectBPart0;
typedef struct {
    int m0;
    int m1;
    float m2;
    int m3;
} EffectBPart1;
typedef struct {
    float m0;
    float m1;
} EffectBPart2;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    float f18;
    int f1C;
    int f20;
    float f24;
    int f28;
    int f2C;
    EffectBPart2 g30;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    int f74;
    int f78;
    int f7C;
    float f80;
    int f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    int f98;
    float f9C;
    float fA0;
    float fA4;
    float fA8;
    float fAC;
    float fB0;
    float fB4;
    float fB8;
    int fBC;
    float fC0;
    float fC4;
    float fC8;
} EffectB;
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_002EFA30;
extern float D_002EFA40;
extern EffectA D_002EFA48;
extern EffectB D_002EFB80[3];
extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }

/* Writes one record, steps to the next one and counts it. The retail code keeps the number of records left: it holds 2 and then 1 in a saved
   register, although nothing reads it. */
#define ADD_ENTRY(next, left, shape...) (*(next) = (EffectB)shape, (next)++, (left)--)

void func_1101C8(int initialize, int priority)
{
    EffectB *entry;
    int left;

    if (priority == 0xFFFF && initialize != 0) {
        D_002EFA30.a = 0;
        D_002EFA30.b = 0;
        D_002EFA30.c = 0;
        D_002EFA30.d = 1.0f;
        INIT_DECAY(D_002EFA40, -(0.5f * STEP))
        D_002EFA48 = (EffectA){
            .f04 = 10.0f,
            .f08 = 1,
            .f0C = STEP,
            .f10 = (0.022222225f * STEP * STEP),
            .f14 = 1.04f,
            .f18 = 0.041599996f,
            .f1C = -2.0071287f,
            .f20 = -1.134464f,
            .f24 = 3.0f,
            .f28 = STEP,
            .f2C = 250.0f,
            .f34 = 1.04f,
            .f38 = 0.041599996f,
            .f3C = 500.0f,
            .g40 = { 50.0f, 0, 30.0f, 0, 10.0f, 1.0f, 4, 25.0f, 50.0f, 3, 0, 12.5f, 3, 0, 12.5f },
            .f7C = (0.020943953f * STEP),
            .f80 = (0.052359883f * STEP),
            .f84 = 0.125f,
            .f88 = 0.2f,
            .f8C = (0.07853982f * 30.0f / 25.0f),
            .f90 = (0.15707964f * 30.0f / 25.0f),
            .f94 = 0.05f,
            .f98 = 0.1f,
            .f9C = (0.020943953f * STEP),
            .fA0 = (0.052359883f * STEP),
            .fA4 = 0.75f,
            .fA8 = 1.2f,
            .fAC = (0.07853982f * 30.0f / 25.0f),
            .fB0 = (0.15707964f * 30.0f / 25.0f),
            .fB4 = 0.3f,
            .fB8 = 0.6f,
            .fBC = (0.06666667f * STEP * STEP),
            .fC0 = 0.06f,
            .fC4 = expf(-0.06f),
            .fC8 = 1.0f,
            .fCC = (0.16755162f * STEP),
            .fD0 = (0.25132746f * STEP),
            .fD4 = 0.0375f,
            .fD8 = 0.05f,
            .fDC = (0.16755162f * STEP),
            .fE0 = (0.25132746f * STEP),
            .fE4 = 0.05f,
            .fE8 = 0.075f,
            .f110 = -(2.0f * STEP),
            .f114 = 0.15f,
            .f118 = 0.06544985f,
            .f11C = 5.0f,
            .f120 = 5.0f
        };
        entry = D_002EFB80;
        left = 2;
        ADD_ENTRY(entry, left, {
            .f00 = 2,
            .f04 = 2,
            .f08 = 3,
            .f0C = 4,
            .f18 = -1.5707964f,
            .f1C = -1,
            .f24 = 1.5707964f,
            .f2C = -1,
            .g30 = { 0.0f, 0.25f },
            .f78 = 1,
            .f80 = -0.5f,
            .f88 = (0.6666667f * STEP),
            .f8C = expf(-(0.6666667f * STEP)),
            .f90 = -1.9198622f,
            .f94 = 1.9198622f,
            .f9C = (0.6666667f * STEP),
            .fA0 = expf(-(0.6666667f * STEP)),
            .fA4 = 12.5f,
            .fA8 = 20.0f,
            .fAC = 0.5235988f,
            .fB0 = 1.308997f,
            .fB4 = (0.25f * STEP),
            .fB8 = expf(-(0.25f * STEP)),
            .fC0 = 0.87266463f,
            .fC4 = (0.25f * STEP),
            .fC8 = expf(-(0.25f * STEP))
        });
        ADD_ENTRY(entry, left, {
            .f00 = 1,
            .f04 = -1,
            .f08 = 6,
            .f0C = 6,
            .f1C = -1,
            .f2C = -1,
            .g30 = { 0.15f, 0.0f },
            .f78 = 1,
            .f80 = 0.707f,
            .f88 = (0.6666667f * STEP),
            .f8C = expf(-(0.6666667f * STEP)),
            .f90 = -0.2617994f,
            .f94 = 0.2617994f,
            .f9C = (0.6666667f * STEP),
            .fA0 = expf(-(0.6666667f * STEP)),
            .fA4 = 12.5f,
            .fA8 = 20.0f,
            .fB4 = (0.25f * STEP),
            .fB8 = expf(-(0.25f * STEP)),
            .fC4 = (0.25f * STEP),
            .fC8 = expf(-(0.25f * STEP))
        });
        ADD_ENTRY(entry, left, {
            .f00 = 1,
            .f04 = -1,
            .f08 = 5,
            .f0C = 5,
            .f1C = -1,
            .f2C = -1,
            .g30 = { 0.15f, 0.0f },
            .f78 = 1,
            .f80 = 0.707f,
            .f88 = (0.6666667f * STEP),
            .f8C = expf(-(0.6666667f * STEP)),
            .f90 = -0.2617994f,
            .f94 = 0.2617994f,
            .f9C = (0.6666667f * STEP),
            .fA0 = expf(-(0.6666667f * STEP)),
            .fA4 = 12.5f,
            .fA8 = 20.0f,
            .fB4 = (0.25f * STEP),
            .fB8 = expf(-(0.25f * STEP)),
            .fC4 = (0.25f * STEP),
            .fC8 = expf(-(0.25f * STEP))
        });
    }
}
