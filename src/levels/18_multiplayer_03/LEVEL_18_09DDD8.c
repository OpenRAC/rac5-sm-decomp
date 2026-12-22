/* RAC5 role
 * Symbol: func_09DDD8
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
 *   switch LEVEL_01:0x1FC110 is set. func_09ABD8 and func_09A990 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0026BC10 and the
 *   countdown D_0026BC18 are set once from D_001AB218 and D_001AB5F0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x09DDD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x09DDD8 */
extern int D_001AB218;
extern int D_001AB5F0;
extern int D_001AB5F4;
extern float D_001AB5F8;
extern float D_001AB5FC;
extern float D_001AB600;
extern float D_001AB604;
extern float D_001AB608;
extern unsigned char D_001AB60C;
extern unsigned char D_001AB60D;
extern int D_0026BC10;
extern int D_0026BC14;
extern int D_0026BC18;
extern int D_0026BC1C;

extern void func_09ABD8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_09A990(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_09DDD8(void)
{
    if (!D_0026BC14) {
        D_0026BC14 = 1;
        D_0026BC10 = D_001AB218;
    }
    func_09ABD8(D_0026BC10, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0026BC1C) {
        D_0026BC1C = 1;
        D_0026BC18 = D_001AB5F0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0026BC18--;
        if (D_0026BC18 == 0) {
            D_0026BC18 = D_001AB5F0;
            D_001AB5F4 += 2;
            D_001AB5F4 = D_001AB5F4 > 15 ? 0 : D_001AB5F4;
        }
        step = D_001AB5F4;
        D_001AB5F8 += D_001AB600 * moves[step];
        D_001AB5FC += D_001AB600 * moves[step + 1];
        D_001AB608 += D_001AB604 * turns[step >> 1];
        D_001AB60C += D_001AB60D;
        func_09A990(D_0026BC10, 200, 200, 64, D_001AB5F8, D_001AB5FC, 64, D_001AB60C << 24 | 0xFFFFFF, D_001AB60C | 0x80FFFF00,
                    D_001AB60C << 16 | 0xFF000000, D_001AB60C << 8 | 0x800000FF, D_001AB608);
    }
}
