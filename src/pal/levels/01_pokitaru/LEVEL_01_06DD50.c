/* RAC5 role
 * Symbol: func_06DD50
 * Name: InitializeDecayPair
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Resets the header and writes the same decay factor to two globals.
 * Evidence: Both powf calls use 0.98 and the PAL frame ratio.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x06DEC8
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00239268;
extern float D_00239278;
extern float D_0023927C;

extern float powf(float a0, float a1);

void func_06DD50(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *p = &D_00239278;
            float *q = &D_0023927C;
            D_00239268.f_00 = 0;
            D_00239268.f_04 = 0;
            D_00239268.f_08 = 0;
            D_00239268.f_0C = 1.0f;
            *p = powf(0.98f, 30.0f * (1.0f / 25));
            *q = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
