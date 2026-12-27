/* RAC5 role
 * Symbol: func_1412D0
 * Name: InitializeEffectParameters
 * Kind: descriptive
 * Subsystem: Effects
 * Confidence: medium
 * Behavior: On a nonzero initialization request with mode 0xFFFF, resets the
 *   global record and installs tuning values.
 * Evidence: The writes to D_003A7088 precede the parameter copy. The powf
 *   exponent accounts for frame duration. Individual field meanings remain
 *   uncertain.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1425A0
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

extern Head D_003A7088;
extern Record D_003A7098;
extern char D_00230368;
extern void *memset(void *dst, int value, unsigned int size);
extern float powf(float value, float exponent);

void func_1412D0(void *object, int mode) {
    Record local;

    if (mode == 0xFFFF && object != 0) {
        Record *destination = &D_003A7098;
        D_003A7088.a = 0;
        D_003A7088.b = 0;
        D_003A7088.c = 0;
        D_003A7088.d = 1.0f;
        memset(&local, 0, sizeof local);
        local.f00 = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.f04 = powf(0.949999988079071f, 30.0f * (1.0f / 25.0f));
        local.f0C = 1.0f;
        local.f10 = 0.0016f;
        local.f14 = 0.0032f;
        local.f18 = 0.006f;
        local.f1C = 0.012f;
        local.data20 = &D_00230368;
        *destination = local;
    }
}
