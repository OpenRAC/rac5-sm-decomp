/* RAC5 role
 * Symbol: func_012408
 * Name: ResetFrameParameters
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Clear three words and restore a scale of one and a step of 1/25 s when the
 *   first argument is nonzero and the second is 0xFFFF.
 * Evidence: func_012A70 supplies 1 and 0xFFFF. The three cleared fields of D_22F558 have
 *   no established meaning.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x012430
 */
typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_1DE258;
extern float D_1DE268;

void func_012408(int a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_1DE258.f_0C = 1.0f;
            D_1DE268 = (1.0f / 25.0f);
            D_1DE258.i_00 = 0;
            D_1DE258.i_08 = 0;
            D_1DE258.i_04 = 0;
        }
    }
}
