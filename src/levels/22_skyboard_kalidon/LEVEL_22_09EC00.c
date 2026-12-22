/* RAC5 role
 * Symbol: func_09EC00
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
 *   switch LEVEL_01:0x1FC110 is set. func_09BAE8 and func_09B8A0 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00273140 and the
 *   countdown D_00273148 are set once from D_0015B158 and D_0015B4B0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x09EC00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x09EC00 */
extern int D_0015B158;
extern int D_0015B4B0;
extern int D_0015B4B4;
extern float D_0015B4B8;
extern float D_0015B4BC;
extern float D_0015B4C0;
extern float D_0015B4C4;
extern float D_0015B4C8;
extern unsigned char D_0015B4CC;
extern unsigned char D_0015B4CD;
extern int D_00273140;
extern int D_00273144;
extern int D_00273148;
extern int D_0027314C;

extern void func_09BAE8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_09B8A0(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_09EC00(void)
{
    if (!D_00273144) {
        D_00273144 = 1;
        D_00273140 = D_0015B158;
    }
    func_09BAE8(D_00273140, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0027314C) {
        D_0027314C = 1;
        D_00273148 = D_0015B4B0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00273148--;
        if (D_00273148 == 0) {
            D_00273148 = D_0015B4B0;
            D_0015B4B4 += 2;
            D_0015B4B4 = D_0015B4B4 > 15 ? 0 : D_0015B4B4;
        }
        step = D_0015B4B4;
        D_0015B4B8 += D_0015B4C0 * moves[step];
        D_0015B4BC += D_0015B4C0 * moves[step + 1];
        D_0015B4C8 += D_0015B4C4 * turns[step >> 1];
        D_0015B4CC += D_0015B4CD;
        func_09B8A0(D_00273140, 200, 200, 64, D_0015B4B8, D_0015B4BC, 64, D_0015B4CC << 24 | 0xFFFFFF, D_0015B4CC | 0x80FFFF00,
                    D_0015B4CC << 16 | 0xFF000000, D_0015B4CC << 8 | 0x800000FF, D_0015B4C8);
    }
}
