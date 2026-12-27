/* RAC5 role
 * Symbol: func_134990
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_0037E508 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x135C60
 */

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    void *data20;
} Record;

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Head;

extern Head D_0037E508;
extern Record D_0037E518;
extern char D_0020A3E8;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_134990(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_0037E518;
        D_0037E508.a = 0;
        D_0037E508.b = 0;
        D_0037E508.c = 0;
        D_0037E508.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.f04 = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.f0C = 1.0f;
        local.f10 = 0.0016f;
        local.f14 = 0.0032f;
        local.f18 = 0.006f;
        local.f1C = 0.012f;
        local.data20 = &D_0020A3E8;
        *destination = local;
    }
}
