/* RAC5 role
 * Symbol: func_1C2EE8
 * Name: InitializeEffectParameters
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and loads default effect parameters.
 * Evidence: The guarded initialization stores timing values and weights
 *   computed by powf. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1C43B8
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
    unsigned int color28;
    float f2C;
    float f30;
    unsigned char flag34;
    unsigned char padding[3];
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_003E85E0;
extern Record D_003E85F0;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1C2EE8(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003E85F0;
        D_003E85E0.a = 0;
        D_003E85E0.b = 0;
        D_003E85E0.c = 0;
        D_003E85E0.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = 0.10000000149011612f;
        local.f04 = 0.20000000298023224f;
        local.f08 = 0.20000000298023224f;
        local.f0C = 0.30000001192092896f;
        local.f10 = 25.0f;
        local.f14 = 37.5f;
        local.f18 = (1.0f / 25);
        local.f1C = (3.0f / 25);
        local.f20 = (0.0033333338797092438f * STEP * STEP);
        local.f24 = (0.20943953096866608f * STEP);
        local.color28 = 0xFFFFFFFFu;
        local.f2C = powf(0.800000011920929f, 30.0f * (1.0f / 25));
        local.f30 = powf(0.8500000238418579f, 30.0f * (1.0f / 25));
        local.flag34 = 1;
        *destination = local;
    }
}
