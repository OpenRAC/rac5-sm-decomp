/* RAC5 role
 * Symbol: func_1D5448
 * Name: InitializeEffectParameters
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and loads default effect parameters.
 * Evidence: The guarded initialization stores timing values and weights
 *   computed by powf. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1D6940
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

extern Head D_003B04E8;
extern Record D_003B04F8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1D5448(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003B04F8;
        D_003B04E8.a = 0;
        D_003B04E8.b = 0;
        D_003B04E8.c = 0;
        D_003B04E8.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xAA375660u;
        local.color1 = 0xBB52828Fu;
        local.color08 = 0x00DDDDDDu;
        local.color0C = 0x00FFFFFFu;
        local.first10 = 12;
        local.second14 = 25;
        local.f18 = (1.0f / 25);
        local.f1C = (2.0f / 25);
        local.f20 = 20.0f;
        local.f24 = 0.25f;
        local.f28 = 0.30000001192092896f;
        local.f2C = 0.15000000596046448f;
        local.f30 = 0.20000000298023224f;
        local.f34 = (0.05235988274216652f * STEP);
        local.f38 = (0.10471976548433304f * STEP);
        local.f3C = 6.2831854820251465f;
        local.f40 = powf(1.0f, 30.0f * (1.0f / 25));
        local.f44 = powf(1.0f, 30.0f * (1.0f / 25));
        local.byte49 = 46;
        *destination = local;
    }
}
