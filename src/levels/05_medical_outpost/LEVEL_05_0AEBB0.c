/* RAC5 role
 * Symbol: func_0AEBB0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0ABA98 and func_0AB850 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00309440 and the
 *   countdown D_00309448 are set once from D_001EB158 and D_001EB4B0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0AEBB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0AEBB0 */
extern int D_001EB158;
extern int D_001EB4B0;
extern int D_001EB4B4;
extern float D_001EB4B8;
extern float D_001EB4BC;
extern float D_001EB4C0;
extern float D_001EB4C4;
extern float D_001EB4C8;
extern unsigned char D_001EB4CC;
extern unsigned char D_001EB4CD;
extern int D_00309440;
extern int D_00309444;
extern int D_00309448;
extern int D_0030944C;

extern void func_0ABA98(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AB850(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0AEBB0(void)
{
    if (!D_00309444) {
        D_00309444 = 1;
        D_00309440 = D_001EB158;
    }
    func_0ABA98(D_00309440, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0030944C) {
        D_0030944C = 1;
        D_00309448 = D_001EB4B0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00309448--;
        if (D_00309448 == 0) {
            D_00309448 = D_001EB4B0;
            D_001EB4B4 += 2;
            D_001EB4B4 = D_001EB4B4 > 15 ? 0 : D_001EB4B4;
        }
        step = D_001EB4B4;
        D_001EB4B8 += D_001EB4C0 * moves[step];
        D_001EB4BC += D_001EB4C0 * moves[step + 1];
        D_001EB4C8 += D_001EB4C4 * turns[step >> 1];
        D_001EB4CC += D_001EB4CD;
        func_0AB850(D_00309440, 200, 200, 64, D_001EB4B8, D_001EB4BC, 64, D_001EB4CC << 24 | 0xFFFFFF, D_001EB4CC | 0x80FFFF00,
                    D_001EB4CC << 16 | 0xFF000000, D_001EB4CC << 8 | 0x800000FF, D_001EB4C8);
    }
}
