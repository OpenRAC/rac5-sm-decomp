/* RAC5 role
 * Symbol: func_141A98
 * Name: ResetDecayRecord
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and computes a decay weight from 0.98.
 * Evidence: The 0xFFFF path clears three fields and stores the powf result.
 *   The original name is unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x142D98
 */

typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_37D8C8;
extern float D_37D8D8;

extern float powf(float alpha, float beta);

void func_141A98(Rec *a0, int a1)
{
    float *pf;

    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_37D8C8.i_00 = 0;
            D_37D8C8.i_04 = 0;
            D_37D8C8.i_08 = 0;
            D_37D8C8.f_0C = 1.0f;
            pf = &D_37D8D8;
            *pf = powf(0.98f, 30.0f * (1.0f / 25));
        }
    }
}
