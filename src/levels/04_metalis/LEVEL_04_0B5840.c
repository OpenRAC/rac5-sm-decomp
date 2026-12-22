/* RAC5 role
 * Symbol: func_0B5840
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
 *   switch LEVEL_01:0x1FC110 is set. func_0B2728 and func_0B24E0 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00337D80 and the
 *   countdown D_00337D88 are set once from D_00215298 and D_002155F0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B5840; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B5840 */
extern int D_00215298;
extern int D_002155F0;
extern int D_002155F4;
extern float D_002155F8;
extern float D_002155FC;
extern float D_00215600;
extern float D_00215604;
extern float D_00215608;
extern unsigned char D_0021560C;
extern unsigned char D_0021560D;
extern int D_00337D80;
extern int D_00337D84;
extern int D_00337D88;
extern int D_00337D8C;

extern void func_0B2728(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0B24E0(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B5840(void)
{
    if (!D_00337D84) {
        D_00337D84 = 1;
        D_00337D80 = D_00215298;
    }
    func_0B2728(D_00337D80, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_00337D8C) {
        D_00337D8C = 1;
        D_00337D88 = D_002155F0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00337D88--;
        if (D_00337D88 == 0) {
            D_00337D88 = D_002155F0;
            D_002155F4 += 2;
            D_002155F4 = D_002155F4 > 15 ? 0 : D_002155F4;
        }
        step = D_002155F4;
        D_002155F8 += D_00215600 * moves[step];
        D_002155FC += D_00215600 * moves[step + 1];
        D_00215608 += D_00215604 * turns[step >> 1];
        D_0021560C += D_0021560D;
        func_0B24E0(D_00337D80, 200, 200, 64, D_002155F8, D_002155FC, 64, D_0021560C << 24 | 0xFFFFFF, D_0021560C | 0x80FFFF00,
                    D_0021560C << 16 | 0xFF000000, D_0021560C << 8 | 0x800000FF, D_00215608);
    }
}
