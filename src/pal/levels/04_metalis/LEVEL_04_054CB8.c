/* RAC5 role
 * Symbol: func_054CB8
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_00253510 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x054E20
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
    float f34;
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_00253510;
extern Record D_00253520;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_054CB8(int enable, int id)
{
    if (id == 0xFFFF && enable) {
        Record local;
        Record *destination = &D_00253520;

        D_00253510.a = 0;
        D_00253510.b = 0;
        D_00253510.c = 0;
        D_00253510.d = 1.0f;
        memset(&local, 0, sizeof(Record));
        local.f00 = 0.10000000149011612f;
        local.f04 = 0.20000000298023224f;
        local.f08 = 0.30000001192092896f;
        local.f0C = 0.4000000059604645f;
        local.f10 = 12.5f;
        local.f14 = 18.75f;
        local.f18 = (1.0f / 25.0f);
        local.f1C = 0.12f;
        local.f20 = 0.0016f;
        local.f24 = (0.20943953096866608f * STEP);
        local.color28 = 0xFF5FB3BFu;
        local.f2C = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.f30 = powf(0.9700000286102295f, 30.0f * (1.0f / 25.0f));
        *destination = local;
    }
}
