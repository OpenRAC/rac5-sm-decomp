/* RAC5 role
 * Symbol: func_012688
 * Name: ResetFrameParameters
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Clear three words and restore a scale of one and a step of 1/25 s when the
 *   first argument is nonzero and the second is 0xFFFF.
 * Evidence: func_0126D8 supplies 1 and 0xFFFF. The three cleared fields of D_1FB458 have
 *   no established meaning.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0126E0
 */
typedef struct {
    int i_00;
    int i_04;
    int i_08;
    float f_0C;
} Rec;

extern Rec D_1FB458;
extern float D_1FB468;

void func_012688(int a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            D_1FB458.f_0C = 1.0f;
            D_1FB468 = (1.0f / 25.0f);
            D_1FB458.i_00 = 0;
            D_1FB458.i_08 = 0;
            D_1FB458.i_04 = 0;
        }
    }
}
