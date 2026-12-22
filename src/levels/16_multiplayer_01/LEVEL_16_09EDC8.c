/* RAC5 role
 * Symbol: func_09EDC8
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
 *   switch LEVEL_01:0x1FC110 is set. func_09BBC8 and func_09B980 draw an icon
 *   by index from LEVEL_01:0x1FB9D0. The icon index D_0026B890 and the
 *   countdown D_0026B898 are set once from D_001A9D98 and D_001AA170 behind
 *   two flags, like local statics.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x09EDC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x09EDC8 */
extern int D_001A9D98;
extern int D_001AA170;
extern int D_001AA174;
extern float D_001AA178;
extern float D_001AA17C;
extern float D_001AA180;
extern float D_001AA184;
extern float D_001AA188;
extern unsigned char D_001AA18C;
extern unsigned char D_001AA18D;
extern int D_0026B890;
extern int D_0026B894;
extern int D_0026B898;
extern int D_0026B89C;

extern void func_09BBC8(int index, short x, short y, unsigned short width, unsigned short height, unsigned int color);
extern void func_09B980(int index, short x, short y, unsigned short width, float offset_x, float offset_y, unsigned short height, int first, int second,
                        int third, int fourth, float angle);

void func_09EDC8(void)
{
    if (!D_0026B894) {
        D_0026B894 = 1;
        D_0026B890 = D_001A9D98;
    }
    func_09BBC8(D_0026B890, 100, 100, 32, 32, 0xFFFFFFFF);
    if (!D_0026B89C) {
        D_0026B89C = 1;
        D_0026B898 = D_001AA170;
    }
    {
        float moves[16] = {
            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f,
            0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        };
        float turns[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f, 0.0f};
        int step;

        D_0026B898--;
        if (D_0026B898 == 0) {
            D_0026B898 = D_001AA170;
            D_001AA174 += 2;
            D_001AA174 = D_001AA174 > 15 ? 0 : D_001AA174;
        }
        step = D_001AA174;
        D_001AA178 += D_001AA180 * moves[step];
        D_001AA17C += D_001AA180 * moves[step + 1];
        D_001AA188 += D_001AA184 * turns[step >> 1];
        D_001AA18C += D_001AA18D;
        func_09B980(D_0026B890, 200, 200, 64, D_001AA178, D_001AA17C, 64, D_001AA18C << 24 | 0xFFFFFF, D_001AA18C | 0x80FFFF00,
                    D_001AA18C << 16 | 0xFF000000, D_001AA18C << 8 | 0x800000FF, D_001AA188);
    }
}
