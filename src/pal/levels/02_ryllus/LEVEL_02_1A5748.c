/* RAC5 role
 * Symbol: func_1A5748
 * Name: InitializeTuning1A4E38
 * Kind: inferred
 * Subsystem: Level state
 * Confidence: medium
 * Behavior: Resets the shared block and fills a parameter record with timed
 *   values and decay factors.
 * Evidence: The mode check for 0xFFFF guards the record copy and two powf
 *   calls. The field meanings are inferred.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1A6BD8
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

extern Head D_003AEC98;
extern Record D_003AECA8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1A5748(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003AECA8;
        D_003AEC98.a = 0;
        D_003AEC98.b = 0;
        D_003AEC98.c = 0;
        D_003AEC98.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = 0.699999988079071f;
        local.f04 = 0.800000011920929f;
        local.f08 = 1.0f;
        local.f0C = 1.5f;
        local.f10 = 37.5f;
        local.f14 = 50.0f;
        local.f18 = (1.0f / 25);
        local.f1C = 0.12f;
        local.f20 = 0.0016f;
        local.f24 = (0.10471976548433304f * STEP);
        local.color28 = 0x805F769Bu;
        local.f2C = powf(0.949999988079071f, (30.0f * (1.0f / 25)));
        local.f30 = powf(0.9700000286102295f, (30.0f * (1.0f / 25)));
        *destination = local;
    }
}
