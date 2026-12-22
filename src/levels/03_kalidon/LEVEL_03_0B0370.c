/* RAC5 role
 * Symbol: func_0B0370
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
 *   switch LEVEL_01:0x1FC110 is set. func_0AD258 and func_0AD010 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00338400 and the
 *   countdown D_00338408 are set once from D_00214458 and D_002147B0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B0370; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B0370 */
extern int D_00214458;
extern int D_002147B0;
extern int D_002147B4;
extern float D_002147B8;
extern float D_002147BC;
extern float D_002147C0;
extern float D_002147C4;
extern float D_002147C8;
extern unsigned char D_002147CC;
extern unsigned char D_002147CD;
extern int D_00338400;
extern int D_00338404;
extern int D_00338408;
extern int D_0033840C;

extern void func_0AD258(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AD010(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B0370(void)
{
    if (!D_00338404) {
        D_00338404 = 1;
        D_00338400 = D_00214458;
    }
    func_0AD258(D_00338400, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0033840C) {
        D_0033840C = 1;
        D_00338408 = D_002147B0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00338408--;
        if (D_00338408 == 0) {
            D_00338408 = D_002147B0;
            D_002147B4 += 2;
            D_002147B4 = D_002147B4 > 15 ? 0 : D_002147B4;
        }
        step = D_002147B4;
        D_002147B8 += D_002147C0 * moves[step];
        D_002147BC += D_002147C0 * moves[step + 1];
        D_002147C8 += D_002147C4 * turns[step >> 1];
        D_002147CC += D_002147CD;
        func_0AD010(D_00338400, 200, 200, 64, D_002147B8, D_002147BC, 64, D_002147CC << 24 | 0xFFFFFF, D_002147CC | 0x80FFFF00,
                    D_002147CC << 16 | 0xFF000000, D_002147CC << 8 | 0x800000FF, D_002147C8);
    }
}
