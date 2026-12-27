/* RAC5 role
 * Symbol: func_17ADF0
 * Name: InitializeDecayRecord
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Clears the record and sets its last field to one on a non-null reset request.
 * Evidence: The stores to D_002E5A70 and D_002E5A74 set a decay factor and 2.25.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x17C1A0
 */

typedef struct {
    int w0;
    int w4;
    int w8;
    float wC;
} Rec16b;

extern Rec16b D_002E5A60;
extern float D_002E5A70;
extern float D_002E5A74;
extern float powf(float x, float y);

void func_17ADF0(char *a0, int a1)
{
    float *dst;
    Rec16b *p;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    D_002E5A60.w0 = 0;
    p = &D_002E5A60;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 1.0f;
    dst = &D_002E5A70;
    *dst = powf(0.98f, 30.0f * (1.0f / 25));
    D_002E5A74 = 2.25f;
}
