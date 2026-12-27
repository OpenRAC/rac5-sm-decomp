/* RAC5 role
 * Symbol: func_21B320
 * Name: InitParticleTuning
 * Kind: inferred
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Resets the shared orientation and prepares four gray colors and motion
 *   parameters. Sets angular steps near 3.6 and 7.2 degrees and adjusts both damping
 *   factors for 25 updates per second.
 * Evidence: The initializer passes selector 0xFFFF. Raising 0.99 and 0.995 to 1.2
 *   preserves decay over time, but the particle type is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x21C8A0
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

extern Head D_003EB828;
extern Record D_003EB838;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_21B320(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003EB838;
        D_003EB828.a = 0;
        D_003EB828.b = 0;
        D_003EB828.c = 0;
        D_003EB828.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xAA666666u;
        local.color1 = 0xBB888888u;
        local.color2 = 0x00DDDDDDu;
        local.color3 = 0x00FFFFFFu;
        local.first = 12;
        local.second = 25;
        local.f18 = (1.0f / 50.0f);
        local.f1C = 0.06f;
        local.f20 = 0.019999999552965164f;
        local.f24 = 0.07999999821186066f;
        local.f28 = 0.15000000596046448f;
        local.f2C = 0.30000001192092896f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9900000095367432f, STEP);
        local.f3C = powf(0.9950000047683716f, STEP);
        *destination = local;
    }
}
