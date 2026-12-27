/* RAC5 role
 * Symbol: func_15C7B0
 * Name: ResetDecayRecord
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and computes a decay weight from 0.98.
 * Evidence: The 0xFFFF path clears three fields and stores the powf result.
 *   The original name is unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x15DAC8
 */

typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_3AC268;
extern float D_3AC278;

extern float powf(float alpha, float beta);

void func_15C7B0(Rec *a0, int a1)
{
    float *pf;

    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_3AC268.i_00 = 0;
            D_3AC268.i_04 = 0;
            D_3AC268.i_08 = 0;
            D_3AC268.f_0C = 1.0f;
            pf = &D_3AC278;
            *pf = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
