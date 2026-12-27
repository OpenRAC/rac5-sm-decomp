/* RAC5 role
 * Symbol: func_075510
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_0023A060 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0756B0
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

extern Head D_0023A060;
extern Record D_0023A070;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_075510(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_0023A070;
        D_0023A060.a = 0;
        D_0023A060.b = 0;
        D_0023A060.c = 0;
        D_0023A060.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xFF228800u;
        local.color1 = 0xFF44FF00u;
        local.color2 = 0x00228800u;
        local.color3 = 0x0044FF00u;
        local.first = 12;
        local.second = 25;
        local.f18 = 0.006f;
        local.f1C = 0.012f;
        local.f20 = 0.4000000059604645f;
        local.f24 = 0.6000000238418579f;
        local.f28 = 0.800000011920929f;
        local.f2C = 0.8999999761581421f;
        local.f30 = (0.05235988274216652f * STEP);
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = powf(0.9900000095367432f, 30.0f * (1.0f / 25.0f));
        local.f3C = powf(0.9950000047683716f, 30.0f * (1.0f / 25.0f));
        *destination = local;
    }
}
