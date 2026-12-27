/* RAC5 role
 * Symbol: func_1C46E8
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_003986E8 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1C5BA8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct ShrapnelBurst {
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
    float f40;
    float f44;
    unsigned char tail[4];
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003986E8;
extern Record D_003986F8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1C46E8(int enabled, int mode) {
    Record local;

    if (mode == 0xFFFF && enabled != 0) {
        Record *destination = &D_003986F8;
        D_003986E8.a = 0;
        D_003986E8.b = 0;
        D_003986E8.c = 0;
        D_003986E8.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0xAA666666u;
        local.color1 = 0xBB888888u;
        local.color2 = 0x00DDDDDDu;
        local.color3 = 0x00FFFFFFu;
        local.first = 12;
        local.second = 25;
        local.f18 = 0.06f;
        local.f1C = 0.06f;
        local.f20 = 30.0f;
        local.f24 = 0.029999999329447746f;
        local.f28 = 0.10000000149011612f;
        local.f2C = 0.30000001192092896f;
        local.f30 = 0.4000000059604645f;
        local.f34 = (0.05235988274216652f * STEP);
        local.f38 = (0.10471976548433304f * STEP);
        local.f3C = 0.39269909262657166f;
        local.f40 = powf(0.8999999761581421f, 30.0f * (1.0f / 25.0f));
        local.f44 = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.tail[1] = 2;
        *destination = local;
    }
}
