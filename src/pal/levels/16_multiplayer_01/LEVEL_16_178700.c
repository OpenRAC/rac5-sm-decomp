/* RAC5 role
 * Symbol: func_178700
 * Name: InitColoredParticleTuning
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global header and fills a tuning record of four colors, two lifetimes of 25 and
 *   62 frames and the rates for a step of 1/25 s.
 * Evidence: The body stores the four colors first and calls powf(0.98, 30/25). The
 *   effect that reads the record is not known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x179A68
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned int color0;
    unsigned int color1;
    unsigned int color2;
    unsigned int color3;
    int first;
    int second;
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
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_002E5AA8;
extern Record D_002E5AB8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_178700(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_002E5AB8;
        D_002E5AA8.a = 0;
        D_002E5AA8.b = 0;
        D_002E5AA8.c = 0;
        D_002E5AA8.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0x44BBBBBBu;
        local.color1 = 0x66CCCCCCu;
        local.color2 = 0x00DDDDDDu;
        local.color3 = 0x00FFFFFFu;
        local.first = 25;
        local.second = 62;
        local.f18 = 0.06f;
        local.f1C = 0.12f;
        local.f20 = 0.5f;
        local.f24 = 0.8999999761581421f;
        local.f28 = 0.800000011920929f;
        local.f2C = 1.2000000476837158f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9800000190734863f, STEP);
        local.f3C = powf(0.9900000095367432f, STEP);
        *destination = local;
    }
}
