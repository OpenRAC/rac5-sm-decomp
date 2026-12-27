/* RAC5 role
 * Symbol: func_134850
 * Name: ResetDecayRecord
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and computes a decay weight from 0.98.
 * Evidence: The 0xFFFF path clears three fields and stores the powf result.
 *   The original name is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x135AE0
 */

typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_2D3EB0;
extern float D_2D3EC0;

extern float powf(float alpha, float beta);

void func_134850(Rec *a0, int a1)
{
    float *pf;

    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_2D3EB0.i_00 = 0;
            D_2D3EB0.i_04 = 0;
            D_2D3EB0.i_08 = 0;
            D_2D3EB0.f_0C = 1.0f;
            pf = &D_2D3EC0;
            *pf = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
