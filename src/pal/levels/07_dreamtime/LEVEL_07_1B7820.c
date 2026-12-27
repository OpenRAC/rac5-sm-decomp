/* RAC5 role
 * Symbol: func_1B7820
 * Name: ResetDecayPair
 * Kind: inferred
 * Subsystem: Level state
 * Confidence: medium
 * Behavior: Clears three words and sets the scale to one before computing two
 *   decay factors.
 * Evidence: Both powf results use base 0.8 and go to adjacent globals. Their
 *   consumers are unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1B8D10
 */


typedef struct Blk07_1B7820 {
    int a_00;
    int b_04;
    int c_08;
    float d_0C;
} Blk07_1B7820;

extern Blk07_1B7820 D_003ACBC0;
extern float D_003ACBD0;
extern float D_003ACBD4;
extern float powf(float x, float y);

void func_1B7820(int a0, int a1) {
    float *p0;
    float *p1;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    p0 = &D_003ACBD0;
    p1 = &D_003ACBD4;
    D_003ACBC0.a_00 = 0;
    D_003ACBC0.b_04 = 0;
    D_003ACBC0.c_08 = 0;
    D_003ACBC0.d_0C = 1.0f;
    *p0 = powf(0.8f, 30.0f * (1.0f / 25));
    *p1 = powf(0.8f, 30.0f * (1.0f / 25));
}
