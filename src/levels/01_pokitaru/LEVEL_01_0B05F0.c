/* RAC5 role
 * Symbol: func_0B05F0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0AD4D8 and func_0AD290 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0031D580 and the
 *   countdown D_0031D588 are set once from D_001FBDD8 and D_001FC130 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B05F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B05F0 */
extern int D_001FBDD8;
extern int D_001FC130;
extern int D_001FC134;
extern float D_001FC138;
extern float D_001FC13C;
extern float D_001FC140;
extern float D_001FC144;
extern float D_001FC148;
extern unsigned char D_001FC14C;
extern unsigned char D_001FC14D;
extern int D_0031D580;
extern int D_0031D584;
extern int D_0031D588;
extern int D_0031D58C;

extern void func_0AD4D8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AD290(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B05F0(void)
{
    if (!D_0031D584) {
        D_0031D584 = 1;
        D_0031D580 = D_001FBDD8;
    }
    func_0AD4D8(D_0031D580, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0031D58C) {
        D_0031D58C = 1;
        D_0031D588 = D_001FC130;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0031D588--;
        if (D_0031D588 == 0) {
            D_0031D588 = D_001FC130;
            D_001FC134 += 2;
            D_001FC134 = D_001FC134 > 15 ? 0 : D_001FC134;
        }
        step = D_001FC134;
        D_001FC138 += D_001FC140 * moves[step];
        D_001FC13C += D_001FC140 * moves[step + 1];
        D_001FC148 += D_001FC144 * turns[step >> 1];
        D_001FC14C += D_001FC14D;
        func_0AD290(D_0031D580, 200, 200, 64, D_001FC138, D_001FC13C, 64, D_001FC14C << 24 | 0xFFFFFF, D_001FC14C | 0x80FFFF00,
                    D_001FC14C << 16 | 0xFF000000, D_001FC14C << 8 | 0x800000FF, D_001FC148);
    }
}
