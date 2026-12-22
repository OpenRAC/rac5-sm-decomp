/* RAC5 role
 * Symbol: func_090EB8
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
 *   switch LEVEL_01:0x1FC110 is set. func_08DDA0 and func_08DB58 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_002355C0 and the
 *   countdown D_002355C8 are set once from D_00150A58 and D_00150DB0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x090EB8, LEVEL_21.REL + 0x090EB8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x090EB8 */
extern int D_00150A58;
extern int D_00150DB0;
extern int D_00150DB4;
extern float D_00150DB8;
extern float D_00150DBC;
extern float D_00150DC0;
extern float D_00150DC4;
extern float D_00150DC8;
extern unsigned char D_00150DCC;
extern unsigned char D_00150DCD;
extern int D_002355C0;
extern int D_002355C4;
extern int D_002355C8;
extern int D_002355CC;

extern void func_08DDA0(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_08DB58(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_090EB8(void)
{
    if (!D_002355C4) {
        D_002355C4 = 1;
        D_002355C0 = D_00150A58;
    }
    func_08DDA0(D_002355C0, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_002355CC) {
        D_002355CC = 1;
        D_002355C8 = D_00150DB0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_002355C8--;
        if (D_002355C8 == 0) {
            D_002355C8 = D_00150DB0;
            D_00150DB4 += 2;
            D_00150DB4 = D_00150DB4 > 15 ? 0 : D_00150DB4;
        }
        step = D_00150DB4;
        D_00150DB8 += D_00150DC0 * moves[step];
        D_00150DBC += D_00150DC0 * moves[step + 1];
        D_00150DC8 += D_00150DC4 * turns[step >> 1];
        D_00150DCC += D_00150DCD;
        func_08DB58(D_002355C0, 200, 200, 64, D_00150DB8, D_00150DBC, 64, D_00150DCC << 24 | 0xFFFFFF, D_00150DCC | 0x80FFFF00,
                    D_00150DCC << 16 | 0xFF000000, D_00150DCC << 8 | 0x800000FF, D_00150DC8);
    }
}
