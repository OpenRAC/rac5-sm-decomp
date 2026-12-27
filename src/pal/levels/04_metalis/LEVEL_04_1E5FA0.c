/* RAC5 role
 * Symbol: func_1E5FA0
 * Name: InitEffectTuningRecord
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global header and fills a tuning record of ten floats, a color and two decay
 *   factors for a step of 1/25 s.
 * Evidence: The body calls powf(0.9, 30/25) and powf(0.95, 30/25). The effect that
 *   reads the record is not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1E7430
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    unsigned int color24;
    float f28;
    float f2C;
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003B3E88;
extern Record D_003B3E98;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1E5FA0(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003B3E98;
        D_003B3E88.a = 0;
        D_003B3E88.b = 0;
        D_003B3E88.c = 0;
        D_003B3E88.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = 0.05000000074505806f;
        local.f04 = 0.10000000149011612f;
        local.f08 = 0.10000000149011612f;
        local.f0C = 0.20000000298023224f;
        local.f10 = 5.0f;
        local.f14 = 6.0f;
        local.f18 = 0.16f;
        local.f1C = 0.24f;
        local.f20 = 0.62831855f;
        local.color24 = 0x30FFFFFFu;
        local.f28 = powf(0.8999999761581421f, STEP);
        local.f2C = powf(0.949999988079071f, STEP);
        *destination = local;
    }
}
