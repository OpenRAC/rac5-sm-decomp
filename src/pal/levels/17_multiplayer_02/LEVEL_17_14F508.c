/* RAC5 role
 * Symbol: func_14F508
 * Name: InitDampingRecord
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global record and stores powf(0.95, 30/25) for its step.
 * Evidence: The body tests a1 against 0xFFFF and a0 against zero and calls powf once.
 *   The use of the record is not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1507F8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int w0;
    int w4;
    int w8;
    float wC;
} Rec16;

extern Rec16 D_002D63A8;
extern float D_002D63B8;
extern float powf(float x, float y);

void func_14F508(char *a0, int a1)
{
    Rec16 *p;
    float *dst;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    D_002D63A8.w0 = 0;
    p = &D_002D63A8;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 1.0f;
    dst = &D_002D63B8;
    *dst = powf(0.95f, STEP);
}
