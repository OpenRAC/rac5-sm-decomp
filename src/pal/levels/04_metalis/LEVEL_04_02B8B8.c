/* RAC5 role
 * Symbol: func_02B8B8
 * Name: ResetTuningRecords
 * Kind: inferred
 * Subsystem: Level state
 * Confidence: medium
 * Behavior: Resets a shared block and fills two records with time and decay
 *   parameters.
 * Evidence: The large record goes to D_0024BED0 and the smaller to
 *   D_0024BF50. Their precise uses are unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x02B9B0
 */

/* USA LEVEL_15.REL:0x025388. Two-record initialization hypothesis. */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

typedef struct {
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
    float f40;
    float f44;
    float f48;
    float f4C;
    int i50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    int i68;
    int i6C;
    u32 padding70[3];
} Record124;

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    int i14;
    int i18;
} Record28;

typedef union {
    Record124 big;
    Record28 small;
} Scratch;

extern Head D_0024BEC0;
extern Record124 D_0024BED0;
extern Record28 D_0024BF50;
extern void *memset(void *destination, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_02B8B8(void *object, int mode)
{
    Scratch local;

    if (mode == 0xFFFF && object != 0) {
        Record124 *big_destination = &D_0024BED0;
        D_0024BEC0.a = 0;
        D_0024BEC0.b = 0;
        D_0024BEC0.c = 0;
        D_0024BEC0.d = 1.0f;

        memset(&local.big, 0, sizeof local.big);
        local.big.f00 = 100.0f;
        local.big.f04 = 25.0f;
        local.big.f08 = (0.25f * STEP);
        local.big.f0C = (0.3333333432674408f * STEP);
        local.big.f10 = 0.8700000047683716f;
        local.big.f14 = (0.05235988274216652f * STEP);
        local.big.f18 = (0.41887906193733215f * STEP);
        local.big.f1C = 50.0f;
        local.big.f20 = -(0.0002222222537966445f * STEP * STEP);
        local.big.f24 = 30.0f;
        local.big.f28 = -(0.02222222462296486f * STEP * STEP);
        local.big.f2C = powf(0.6000000238418579f, (30.0f * (1.0f / 25)));
        local.big.f30 = 0.800000011920929f;
        local.big.f34 = 0.699999988079071f;
        local.big.f38 = 0.5f;
        local.big.f3C = 0.6000000238418579f;
        local.big.f40 = 0.008f;
        local.big.f44 = 0.9900000095367432f;
        local.big.f48 = 0.949999988079071f;
        local.big.f4C = (4.5f / STEP);
        local.big.i50 = 2;
        local.big.f54 = 2.5f;
        local.big.f5C = 0.0425f;
        local.big.f60 = 10.0f;
        local.big.f64 = 30.0f;
        local.big.i68 = 0xB69;
        local.big.i6C = 0x200;
        *big_destination = local.big;

        memset(&local.small, 0, sizeof local.small);
        local.small.f00 = 0.0031999676f;
        local.small.f04 = powf(0.8999999761581421f, (30.0f * (1.0f / 25)));
        local.small.f08 = 1.5f;
        local.small.f0C = -0.800000011920929f;
        local.small.f10 = 5.0f;
        local.small.i14 = 1;
        local.small.i18 = 1;
        D_0024BF50 = local.small;
    }
}
