/* RAC5 role
 * Symbol: func_0B25F0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0AF4D8 and func_0AF290 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00332E80 and the
 *   countdown D_00332E88 are set once from D_002100D8 and D_00210430 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B25F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B25F0 */
extern int D_002100D8;
extern int D_00210430;
extern int D_00210434;
extern float D_00210438;
extern float D_0021043C;
extern float D_00210440;
extern float D_00210444;
extern float D_00210448;
extern unsigned char D_0021044C;
extern unsigned char D_0021044D;
extern int D_00332E80;
extern int D_00332E84;
extern int D_00332E88;
extern int D_00332E8C;

extern void func_0AF4D8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AF290(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B25F0(void)
{
    if (!D_00332E84) {
        D_00332E84 = 1;
        D_00332E80 = D_002100D8;
    }
    func_0AF4D8(D_00332E80, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_00332E8C) {
        D_00332E8C = 1;
        D_00332E88 = D_00210430;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00332E88--;
        if (D_00332E88 == 0) {
            D_00332E88 = D_00210430;
            D_00210434 += 2;
            D_00210434 = D_00210434 > 15 ? 0 : D_00210434;
        }
        step = D_00210434;
        D_00210438 += D_00210440 * moves[step];
        D_0021043C += D_00210440 * moves[step + 1];
        D_00210448 += D_00210444 * turns[step >> 1];
        D_0021044C += D_0021044D;
        func_0AF290(D_00332E80, 200, 200, 64, D_00210438, D_0021043C, 64, D_0021044C << 24 | 0xFFFFFF, D_0021044C | 0x80FFFF00,
                    D_0021044C << 16 | 0xFF000000, D_0021044C << 8 | 0x800000FF, D_00210448);
    }
}
