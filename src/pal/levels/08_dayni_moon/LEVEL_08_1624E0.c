/* RAC5 role
 * Symbol: func_1624E0
 * Name: ResetDecayRecord
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and computes a decay weight from 0.98.
 * Evidence: The 0xFFFF path clears three fields and stores the powf result.
 *   The original name is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x163808
 */

typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_3E0DB8;
extern float D_3E0DC8;

extern float powf(float alpha, float beta);

void func_1624E0(Rec *a0, int a1)
{
    float *pf;

    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_3E0DB8.i_00 = 0;
            D_3E0DB8.i_04 = 0;
            D_3E0DB8.i_08 = 0;
            D_3E0DB8.f_0C = 1.0f;
            pf = &D_3E0DC8;
            *pf = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
