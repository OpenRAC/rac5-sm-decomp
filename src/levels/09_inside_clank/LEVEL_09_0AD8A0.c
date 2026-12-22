/* RAC5 role
 * Symbol: func_0AD8A0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0AA788 and func_0AA540 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00304D00 and the
 *   countdown D_00304D08 are set once from D_001E5BD8 and D_001E5F30 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0AD8A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0AD8A0 */
extern int D_001E5BD8;
extern int D_001E5F30;
extern int D_001E5F34;
extern float D_001E5F38;
extern float D_001E5F3C;
extern float D_001E5F40;
extern float D_001E5F44;
extern float D_001E5F48;
extern unsigned char D_001E5F4C;
extern unsigned char D_001E5F4D;
extern int D_00304D00;
extern int D_00304D04;
extern int D_00304D08;
extern int D_00304D0C;

extern void func_0AA788(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AA540(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0AD8A0(void)
{
    if (!D_00304D04) {
        D_00304D04 = 1;
        D_00304D00 = D_001E5BD8;
    }
    func_0AA788(D_00304D00, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_00304D0C) {
        D_00304D0C = 1;
        D_00304D08 = D_001E5F30;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00304D08--;
        if (D_00304D08 == 0) {
            D_00304D08 = D_001E5F30;
            D_001E5F34 += 2;
            D_001E5F34 = D_001E5F34 > 15 ? 0 : D_001E5F34;
        }
        step = D_001E5F34;
        D_001E5F38 += D_001E5F40 * moves[step];
        D_001E5F3C += D_001E5F40 * moves[step + 1];
        D_001E5F48 += D_001E5F44 * turns[step >> 1];
        D_001E5F4C += D_001E5F4D;
        func_0AA540(D_00304D00, 200, 200, 64, D_001E5F38, D_001E5F3C, 64, D_001E5F4C << 24 | 0xFFFFFF, D_001E5F4C | 0x80FFFF00,
                    D_001E5F4C << 16 | 0xFF000000, D_001E5F4C << 8 | 0x800000FF, D_001E5F48);
    }
}
