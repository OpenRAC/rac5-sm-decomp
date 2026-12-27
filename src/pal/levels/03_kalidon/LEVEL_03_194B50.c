/* RAC5 role
 * Symbol: func_194B50
 * Name: InitColoredParticleTuning
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global header and fills a tuning record of four colors, two lifetimes of 12 and
 *   25 frames and the rates for a step of 1/25 s.
 * Evidence: The body stores the four colors first and calls powf for a decay factor.
 *   The effect that reads the record is not known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x196040
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned int color0;
    unsigned int color1;
    int color08;
    unsigned int color0C;
    int first10;
    int second14;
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
    unsigned char byte48;
    unsigned char byte49;
    unsigned char padding[2];
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003B1E00;
extern Record D_003B1E10;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_194B50(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003B1E10;
        D_003B1E00.a = 0;
        D_003B1E00.b = 0;
        D_003B1E00.c = 0;
        D_003B1E00.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xAA666666u;
        local.color1 = 0xBB888888u;
        local.color08 = 0x00DDDDDDu;
        local.color0C = 0x00FFFFFFu;
        local.first10 = 12;
        local.second14 = 25;
        local.f18 = 0.06f;
        local.f1C = 0.06f;
        local.f20 = 20.0f;
        local.f24 = 0.20000000298023224f;
        local.f28 = 0.30000001192092896f;
        local.f2C = 0.5f;
        local.f30 = 0.699999988079071f;
        local.f34 = (0.05235988274216652f * STEP);
        local.f38 = (0.10471976548433304f * STEP);
        local.f3C = 0.39269909262657166f;
        local.f40 = powf(0.8999999761581421f, STEP);
        local.f44 = powf(0.949999988079071f, STEP);
        *destination = local;
    }
}
