/* RAC5 role
 * Symbol: func_18BF50
 * Name: ResetDecayRecord
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a record and computes a decay weight from 0.9.
 * Evidence: The guarded reset stores the powf result beside the record. The
 *   original name is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x18D3D8
 */

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_0037E8F0;
extern float D_0037E900;

extern float powf(float x, float y);

void func_18BF50(void *p, int sel)
{
    if (sel != 0xFFFF)
        return;
    if (p == 0)
        return;
    D_0037E8F0.b = 0;
    D_0037E8F0.c = 0;
    D_0037E8F0.a = 0;
    D_0037E8F0.d = 1.0f;
    {
        float *e = &D_0037E900;
        *e = powf(0.9f, 30.0f * (1.0f / 25));
    }
}
