/* RAC5 role
 * Symbol: func_0B1708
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
 *   switch LEVEL_01:0x1FC110 is set. func_0AE5F0 and func_0AE3A8 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00326980 and the
 *   countdown D_00326988 are set once from D_00204DD8 and D_00205130 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B1708; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B1708 */
extern int D_00204DD8;
extern int D_00205130;
extern int D_00205134;
extern float D_00205138;
extern float D_0020513C;
extern float D_00205140;
extern float D_00205144;
extern float D_00205148;
extern unsigned char D_0020514C;
extern unsigned char D_0020514D;
extern int D_00326980;
extern int D_00326984;
extern int D_00326988;
extern int D_0032698C;

extern void func_0AE5F0(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0AE3A8(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B1708(void)
{
    if (!D_00326984) {
        D_00326984 = 1;
        D_00326980 = D_00204DD8;
    }
    func_0AE5F0(D_00326980, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0032698C) {
        D_0032698C = 1;
        D_00326988 = D_00205130;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00326988--;
        if (D_00326988 == 0) {
            D_00326988 = D_00205130;
            D_00205134 += 2;
            D_00205134 = D_00205134 > 15 ? 0 : D_00205134;
        }
        step = D_00205134;
        D_00205138 += D_00205140 * moves[step];
        D_0020513C += D_00205140 * moves[step + 1];
        D_00205148 += D_00205144 * turns[step >> 1];
        D_0020514C += D_0020514D;
        func_0AE3A8(D_00326980, 200, 200, 64, D_00205138, D_0020513C, 64, D_0020514C << 24 | 0xFFFFFF, D_0020514C | 0x80FFFF00,
                    D_0020514C << 16 | 0xFF000000, D_0020514C << 8 | 0x800000FF, D_00205148);
    }
}
