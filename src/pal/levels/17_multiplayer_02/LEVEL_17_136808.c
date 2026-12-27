/* RAC5 role
 * Symbol: func_136808
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_002D3F20 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x137AA0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    unsigned int color0;
    unsigned int color1;
    int mode08;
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

extern Head D_002D3F20;
extern Record D_002D3F30;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_136808(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_002D3F30;
        D_002D3F20.a = 0;
        D_002D3F20.b = 0;
        D_002D3F20.c = 0;
        D_002D3F20.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.color0 = 0x800099FFu;
        local.color1 = 0x806666FFu;
        local.mode08 = mode;
        local.color0C = 0x00CCCCFFu;
        local.first10 = 25;
        local.second14 = 37;
        local.f18 = 0.192f;
        local.f1C = 0.288f;
        local.f24 = 0.5f;
        local.f28 = 0.75f;
        local.f2C = 1.5f;
        local.f30 = 2.0f;
        local.f34 = (0.10471976548433304f * STEP);
        local.f38 = (0.20943953096866608f * STEP);
        local.f3C = 1.5707963705062866f;
        local.f40 = powf(0.9599999785423279f, 30.0f * (1.0f / 25.0f));
        local.f44 = powf(0.9700000286102295f, 30.0f * (1.0f / 25.0f));
        local.byte49 = 36;
        *destination = local;
    }
}
