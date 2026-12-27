/* RAC5 role
 * Symbol: func_06C6D8
 * Name: InitializeDecayPair
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Resets the header and writes the same decay factor to two globals.
 * Evidence: Both powf calls use 0.98 and the PAL frame ratio.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x06C850
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_002540E8;
extern float D_002540F8;
extern float D_002540FC;

extern float powf(float a0, float a1);

void func_06C6D8(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *p = &D_002540F8;
            float *q = &D_002540FC;
            D_002540E8.f_00 = 0;
            D_002540E8.f_04 = 0;
            D_002540E8.f_08 = 0;
            D_002540E8.f_0C = 1.0f;
            *p = powf(0.98f, 30.0f * (1.0f / 25));
            *q = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
