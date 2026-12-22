/* RAC5 role
 * Symbol: func_09E658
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
 *   switch LEVEL_01:0x1FC110 is set. func_09B458 and func_09B210 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0026BA10 and the
 *   countdown D_0026BA18 are set once from D_001AAF18 and D_001AB2F0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x09E658; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x09E658 */
extern int D_001AAF18;
extern int D_001AB2F0;
extern int D_001AB2F4;
extern float D_001AB2F8;
extern float D_001AB2FC;
extern float D_001AB300;
extern float D_001AB304;
extern float D_001AB308;
extern unsigned char D_001AB30C;
extern unsigned char D_001AB30D;
extern int D_0026BA10;
extern int D_0026BA14;
extern int D_0026BA18;
extern int D_0026BA1C;

extern void func_09B458(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_09B210(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_09E658(void)
{
    if (!D_0026BA14) {
        D_0026BA14 = 1;
        D_0026BA10 = D_001AAF18;
    }
    func_09B458(D_0026BA10, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0026BA1C) {
        D_0026BA1C = 1;
        D_0026BA18 = D_001AB2F0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0026BA18--;
        if (D_0026BA18 == 0) {
            D_0026BA18 = D_001AB2F0;
            D_001AB2F4 += 2;
            D_001AB2F4 = D_001AB2F4 > 15 ? 0 : D_001AB2F4;
        }
        step = D_001AB2F4;
        D_001AB2F8 += D_001AB300 * moves[step];
        D_001AB2FC += D_001AB300 * moves[step + 1];
        D_001AB308 += D_001AB304 * turns[step >> 1];
        D_001AB30C += D_001AB30D;
        func_09B210(D_0026BA10, 200, 200, 64, D_001AB2F8, D_001AB2FC, 64, D_001AB30C << 24 | 0xFFFFFF, D_001AB30C | 0x80FFFF00,
                    D_001AB30C << 16 | 0xFF000000, D_001AB30C << 8 | 0x800000FF, D_001AB308);
    }
}
