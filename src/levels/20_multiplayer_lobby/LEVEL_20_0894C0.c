/* RAC5 role
 * Symbol: func_0894C0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0862C0 and func_086078 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0018F0D0 and the
 *   countdown D_0018F0D8 are set once from D_0010C478 and D_0010C850 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0894C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0894C0 */
extern int D_0010C478;
extern int D_0010C850;
extern int D_0010C854;
extern float D_0010C858;
extern float D_0010C85C;
extern float D_0010C860;
extern float D_0010C864;
extern float D_0010C868;
extern unsigned char D_0010C86C;
extern unsigned char D_0010C86D;
extern int D_0018F0D0;
extern int D_0018F0D4;
extern int D_0018F0D8;
extern int D_0018F0DC;

extern void func_0862C0(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_086078(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0894C0(void)
{
    if (!D_0018F0D4) {
        D_0018F0D4 = 1;
        D_0018F0D0 = D_0010C478;
    }
    func_0862C0(D_0018F0D0, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0018F0DC) {
        D_0018F0DC = 1;
        D_0018F0D8 = D_0010C850;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0018F0D8--;
        if (D_0018F0D8 == 0) {
            D_0018F0D8 = D_0010C850;
            D_0010C854 += 2;
            D_0010C854 = D_0010C854 > 15 ? 0 : D_0010C854;
        }
        step = D_0010C854;
        D_0010C858 += D_0010C860 * moves[step];
        D_0010C85C += D_0010C860 * moves[step + 1];
        D_0010C868 += D_0010C864 * turns[step >> 1];
        D_0010C86C += D_0010C86D;
        func_086078(D_0018F0D0, 200, 200, 64, D_0010C858, D_0010C85C, 64, D_0010C86C << 24 | 0xFFFFFF, D_0010C86C | 0x80FFFF00,
                    D_0010C86C << 16 | 0xFF000000, D_0010C86C << 8 | 0x800000FF, D_0010C868);
    }
}
