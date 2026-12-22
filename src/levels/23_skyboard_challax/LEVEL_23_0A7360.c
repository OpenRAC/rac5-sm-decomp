/* RAC5 role
 * Symbol: func_0A7360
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
 *   switch LEVEL_01:0x1FC110 is set. func_0A4248 and func_0A4000 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_002EE9C0 and the
 *   countdown D_002EE9C8 are set once from D_001CF1D8 and D_001CF530 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A7360; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A7360 */
extern int D_001CF1D8;
extern int D_001CF530;
extern int D_001CF534;
extern float D_001CF538;
extern float D_001CF53C;
extern float D_001CF540;
extern float D_001CF544;
extern float D_001CF548;
extern unsigned char D_001CF54C;
extern unsigned char D_001CF54D;
extern int D_002EE9C0;
extern int D_002EE9C4;
extern int D_002EE9C8;
extern int D_002EE9CC;

extern void func_0A4248(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0A4000(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0A7360(void)
{
    if (!D_002EE9C4) {
        D_002EE9C4 = 1;
        D_002EE9C0 = D_001CF1D8;
    }
    func_0A4248(D_002EE9C0, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_002EE9CC) {
        D_002EE9CC = 1;
        D_002EE9C8 = D_001CF530;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_002EE9C8--;
        if (D_002EE9C8 == 0) {
            D_002EE9C8 = D_001CF530;
            D_001CF534 += 2;
            D_001CF534 = D_001CF534 > 15 ? 0 : D_001CF534;
        }
        step = D_001CF534;
        D_001CF538 += D_001CF540 * moves[step];
        D_001CF53C += D_001CF540 * moves[step + 1];
        D_001CF548 += D_001CF544 * turns[step >> 1];
        D_001CF54C += D_001CF54D;
        func_0A4000(D_002EE9C0, 200, 200, 64, D_001CF538, D_001CF53C, 64, D_001CF54C << 24 | 0xFFFFFF, D_001CF54C | 0x80FFFF00,
                    D_001CF54C << 16 | 0xFF000000, D_001CF54C << 8 | 0x800000FF, D_001CF548);
    }
}
