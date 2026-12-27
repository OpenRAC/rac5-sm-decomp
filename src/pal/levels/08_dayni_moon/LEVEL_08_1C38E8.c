/* RAC5 role
 * Symbol: func_1C38E8
 * Name: InitializeRateDefaults
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Copies a rate and decay record on a non-null reset request.
 * Evidence: The selector check guards two powf calls and a write to D_003E8940.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1C4DC8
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
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003E8930;
extern Record D_003E8940;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1C38E8(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003E8940;
        D_003E8930.a = 0;
        D_003E8930.b = 0;
        D_003E8930.c = 0;
        D_003E8930.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = 0.20000000298023224f;
        local.f04 = 0.3499999940395355f;
        local.f08 = 0.029999999329447746f;
        local.f0C = 0.10000000149011612f;
        local.f10 = (0.2666666805744171f * STEP);
        local.f14 = 0.479999989f;
        local.f18 = (0.008888890035450459f * (STEP * STEP));
        local.f1C = powf(0.949999988079071f, 30.0f * (1.0f / 25));
        local.f20 = powf(0.949999988079071f, 30.0f * (1.0f / 25));
        local.f24 = 0.5f;
        local.f28 = 0.1745329350233078f;
        local.f2C = 0.5235987901687622f;
        local.f30 = (0.06666667014360428f * STEP);
        local.f34 = (0.20000000298023224f * STEP);
        *destination = local;
    }
}
