/* RAC5 role
 * Symbol: func_0BAF28
 * Name: DrawIconDebugTest
 * Kind: inferred
 * Subsystem: User interface / Debug drawing
 * Confidence: medium
 * Behavior: Draws one icon twice for testing: a fixed 32 by 32 copy at 100,
 *   100 and a 64 by 64 copy at 200, 200 that moves, turns and fades. A
 *   countdown advances the step by two and starts again after eight steps;
 *   each step picks a unit move and a turn direction from two small tables,
 *   and the fade value is added to a wrapping byte that is placed in each of
 *   four colors. Returns nothing.
 * Evidence: The HUD draw routine LEVEL_01:0B00D0 calls it only when the
 *   switch LEVEL_01:0x1FC110 is set. func_0B7E10 and func_0B7BC8 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0036C800 and the
 *   countdown D_0036C808 are set once from D_00244C98 and D_00244FF0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BAF28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BAF28 */
extern int D_00244C98;
extern int D_00244FF0;
extern int D_00244FF4;
extern float D_00244FF8;
extern float D_00244FFC;
extern float D_00245000;
extern float D_00245004;
extern float D_00245008;
extern unsigned char D_0024500C;
extern unsigned char D_0024500D;
extern int D_0036C800;
extern int D_0036C804;
extern int D_0036C808;
extern int D_0036C80C;

extern void func_0B7E10(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0B7BC8(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0BAF28(void)
{
    if (!D_0036C804) {
        D_0036C804 = 1;
        D_0036C800 = D_00244C98;
    }
    func_0B7E10(D_0036C800, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0036C80C) {
        D_0036C80C = 1;
        D_0036C808 = D_00244FF0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0036C808--;
        if (D_0036C808 == 0) {
            D_0036C808 = D_00244FF0;
            D_00244FF4 += 2;
            D_00244FF4 = D_00244FF4 > 15 ? 0 : D_00244FF4;
        }
        step = D_00244FF4;
        D_00244FF8 += D_00245000 * moves[step];
        D_00244FFC += D_00245000 * moves[step + 1];
        D_00245008 += D_00245004 * turns[step >> 1];
        D_0024500C += D_0024500D;
        func_0B7BC8(D_0036C800, 200, 200, 64, D_00244FF8, D_00244FFC, 64, D_0024500C << 24 | 0xFFFFFF, D_0024500C | 0x80FFFF00,
                    D_0024500C << 16 | 0xFF000000, D_0024500C << 8 | 0x800000FF, D_00245008);
    }
}
