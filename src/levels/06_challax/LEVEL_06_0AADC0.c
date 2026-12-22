/* RAC5 role
 * Symbol: func_0AADC0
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
 *   switch LEVEL_01:0x1FC110 is set. func_0A7CA8 and func_0A7A60 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0030A300 and the
 *   countdown D_0030A308 are set once from D_001EACD8 and D_001EB030 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0AADC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0AADC0 */
extern int D_001EACD8;
extern int D_001EB030;
extern int D_001EB034;
extern float D_001EB038;
extern float D_001EB03C;
extern float D_001EB040;
extern float D_001EB044;
extern float D_001EB048;
extern unsigned char D_001EB04C;
extern unsigned char D_001EB04D;
extern int D_0030A300;
extern int D_0030A304;
extern int D_0030A308;
extern int D_0030A30C;

extern void func_0A7CA8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0A7A60(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0AADC0(void)
{
    if (!D_0030A304) {
        D_0030A304 = 1;
        D_0030A300 = D_001EACD8;
    }
    func_0A7CA8(D_0030A300, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0030A30C) {
        D_0030A30C = 1;
        D_0030A308 = D_001EB030;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0030A308--;
        if (D_0030A308 == 0) {
            D_0030A308 = D_001EB030;
            D_001EB034 += 2;
            D_001EB034 = D_001EB034 > 15 ? 0 : D_001EB034;
        }
        step = D_001EB034;
        D_001EB038 += D_001EB040 * moves[step];
        D_001EB03C += D_001EB040 * moves[step + 1];
        D_001EB048 += D_001EB044 * turns[step >> 1];
        D_001EB04C += D_001EB04D;
        func_0A7A60(D_0030A300, 200, 200, 64, D_001EB038, D_001EB03C, 64, D_001EB04C << 24 | 0xFFFFFF, D_001EB04C | 0x80FFFF00,
                    D_001EB04C << 16 | 0xFF000000, D_001EB04C << 8 | 0x800000FF, D_001EB048);
    }
}
