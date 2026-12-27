/* RAC5 role
 * Symbol: func_191750
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_003ADF30 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x192AF8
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

extern Head D_003ADF30;
extern Record D_003ADF40;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_191750(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003ADF40;
        D_003ADF30.a = 0;
        D_003ADF30.b = 0;
        D_003ADF30.c = 0;
        D_003ADF30.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xFF000000u;
        local.color1 = 0xFF440044u;
        local.color3 = 0x00440044u;
        local.first = 20;
        local.second = 25;
        local.f20 = 0.05000000074505806f;
        local.f24 = 0.15000000596046448f;
        local.f28 = 0.25f;
        local.f2C = 0.30000001192092896f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9900000095367432f, 30.0f * (1.0f / 25.0f));
        local.f3C = powf(0.9950000047683716f, 30.0f * (1.0f / 25.0f));
        *destination = local;
    }
}
