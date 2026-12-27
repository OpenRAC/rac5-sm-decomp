/* RAC5 role
 * Symbol: func_1C39C0
 * Name: InitializeDecayRecord
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Clears the record and sets its last field to one on a non-null reset request.
 * Evidence: The stores to D_003ADCC8 and D_003ADCCC set a decay factor and 2.25.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1C4EC0
 */

typedef struct {
    int w0;
    int w4;
    int w8;
    float wC;
} Rec16b;

extern Rec16b D_003ADCB8;
extern float D_003ADCC8;
extern float D_003ADCCC;
extern float powf(float x, float y);

void func_1C39C0(char *a0, int a1)
{
    float *dst;
    Rec16b *p;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    D_003ADCB8.w0 = 0;
    p = &D_003ADCB8;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 1.0f;
    dst = &D_003ADCC8;
    *dst = powf(0.98f, 30.0f * (1.0f / 25));
    D_003ADCCC = 2.25f;
}
