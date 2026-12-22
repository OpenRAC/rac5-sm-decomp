/* RAC5 role
 * Symbol: func_09E2C0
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
 *   switch LEVEL_01:0x1FC110 is set. func_09B0C0 and func_09AE78 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0025CB90 and the
 *   countdown D_0025CB98 are set once from D_0019D398 and D_0019D770 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x09E2C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x09E2C0 */
extern int D_0019D398;
extern int D_0019D770;
extern int D_0019D774;
extern float D_0019D778;
extern float D_0019D77C;
extern float D_0019D780;
extern float D_0019D784;
extern float D_0019D788;
extern unsigned char D_0019D78C;
extern unsigned char D_0019D78D;
extern int D_0025CB90;
extern int D_0025CB94;
extern int D_0025CB98;
extern int D_0025CB9C;

extern void func_09B0C0(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_09AE78(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_09E2C0(void)
{
    if (!D_0025CB94) {
        D_0025CB94 = 1;
        D_0025CB90 = D_0019D398;
    }
    func_09B0C0(D_0025CB90, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0025CB9C) {
        D_0025CB9C = 1;
        D_0025CB98 = D_0019D770;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0025CB98--;
        if (D_0025CB98 == 0) {
            D_0025CB98 = D_0019D770;
            D_0019D774 += 2;
            D_0019D774 = D_0019D774 > 15 ? 0 : D_0019D774;
        }
        step = D_0019D774;
        D_0019D778 += D_0019D780 * moves[step];
        D_0019D77C += D_0019D780 * moves[step + 1];
        D_0019D788 += D_0019D784 * turns[step >> 1];
        D_0019D78C += D_0019D78D;
        func_09AE78(D_0025CB90, 200, 200, 64, D_0019D778, D_0019D77C, 64, D_0019D78C << 24 | 0xFFFFFF, D_0019D78C | 0x80FFFF00,
                    D_0019D78C << 16 | 0xFF000000, D_0019D78C << 8 | 0x800000FF, D_0019D788);
    }
}
