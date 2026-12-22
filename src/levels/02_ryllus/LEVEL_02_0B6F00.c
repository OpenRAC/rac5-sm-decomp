/* RAC5 role
 * Symbol: func_0B6F00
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
 *   switch LEVEL_01:0x1FC110 is set. func_0B3DE8 and func_0B3BA0 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_00334A80 and the
 *   countdown D_00334A88 are set once from D_00210D98 and D_002110F0 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B6F00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B6F00 */
extern int D_00210D98;
extern int D_002110F0;
extern int D_002110F4;
extern float D_002110F8;
extern float D_002110FC;
extern float D_00211100;
extern float D_00211104;
extern float D_00211108;
extern unsigned char D_0021110C;
extern unsigned char D_0021110D;
extern int D_00334A80;
extern int D_00334A84;
extern int D_00334A88;
extern int D_00334A8C;

extern void func_0B3DE8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_0B3BA0(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_0B6F00(void)
{
    if (!D_00334A84) {
        D_00334A84 = 1;
        D_00334A80 = D_00210D98;
    }
    func_0B3DE8(D_00334A80, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_00334A8C) {
        D_00334A8C = 1;
        D_00334A88 = D_002110F0;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_00334A88--;
        if (D_00334A88 == 0) {
            D_00334A88 = D_002110F0;
            D_002110F4 += 2;
            D_002110F4 = D_002110F4 > 15 ? 0 : D_002110F4;
        }
        step = D_002110F4;
        D_002110F8 += D_00211100 * moves[step];
        D_002110FC += D_00211100 * moves[step + 1];
        D_00211108 += D_00211104 * turns[step >> 1];
        D_0021110C += D_0021110D;
        func_0B3BA0(D_00334A80, 200, 200, 64, D_002110F8, D_002110FC, 64, D_0021110C << 24 | 0xFFFFFF, D_0021110C | 0x80FFFF00,
                    D_0021110C << 16 | 0xFF000000, D_0021110C << 8 | 0x800000FF, D_00211108);
    }
}
