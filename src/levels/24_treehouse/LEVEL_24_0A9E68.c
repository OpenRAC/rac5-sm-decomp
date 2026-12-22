/* RAC5 role
 * Symbol: func_0A9E68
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
 *   switch LEVEL_01:0x1FC110 is set. func_0A6D50 and func_0A6B08 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_002E9440 and the
 *   countdown D_002E9448 are set once from D_001CCA58 and D_001CCDB0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0A9E68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0A9E68 */
extern int D_001CCA58;
extern int D_001CCDB0;
extern int D_001CCDB4;
extern float D_001CCDB8;
extern float D_001CCDBC;
extern float D_001CCDC0;
extern float D_001CCDC4;
extern float D_001CCDC8;
extern unsigned char D_001CCDCC;
extern unsigned char D_001CCDCD;
extern int D_002E9440;
extern int D_002E9444;
extern int D_002E9448;
extern int D_002E944C;

extern void func_0A6D50(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0A6B08(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0A9E68(void)
{
    if (!D_002E9444) {
        D_002E9444 = 1;
        D_002E9440 = D_001CCA58;
    }
    func_0A6D50(D_002E9440, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_002E944C) {
        D_002E944C = 1;
        D_002E9448 = D_001CCDB0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_002E9448--;
        if (D_002E9448 == 0) {
            D_002E9448 = D_001CCDB0;
            D_001CCDB4 += 2;
            D_001CCDB4 = D_001CCDB4 > 15 ? 0 : D_001CCDB4;
        }
        step = D_001CCDB4;
        D_001CCDB8 += D_001CCDC0 * moves[step];
        D_001CCDBC += D_001CCDC0 * moves[step + 1];
        D_001CCDC8 += D_001CCDC4 * turns[step >> 1];
        D_001CCDCC += D_001CCDCD;
        func_0A6B08(D_002E9440, 200, 200, 64, D_001CCDB8, D_001CCDBC, 64, D_001CCDCC << 24 | 0xFFFFFF, D_001CCDCC | 0x80FFFF00,
                    D_001CCDCC << 16 | 0xFF000000, D_001CCDCC << 8 | 0x800000FF, D_001CCDC8);
    }
}
