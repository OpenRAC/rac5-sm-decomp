/* RAC5 role
 * Symbol: func_125348
 * Name: DrawTwoScoreBoxes
 * Kind: descriptive
 * Subsystem: Interface / Multiplayer
 * Confidence: medium
 * Behavior: When the game mode is 2 and the fade value of the current slot
 *   is not zero, draws a full overlay with that fade as alpha, then a frame of
 *   two pixels around each of two boxes with its own colour and alpha. It then
 *   prints one number at each of the two text positions. The function takes
 *   and returns nothing.
 * Evidence: func_112E00 returns the value compared with 2, D_0019AEA0
 *   selects the slot, D_001D03F0 to D_001D0410 hold the box edges and colours,
 *   and sprintf formats D_001BD4D0 and D_001BD4D4 with one format string
 *   before func_099138 draws each text. The meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x125348; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x125348 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

extern unsigned int func_112E00(void);
extern void func_097540(unsigned int mode, float *offset);
extern void func_09DAF0(int id, int x, int y, int flags, unsigned int color, float sx, float sy, float u, float v);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09BBC8(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);
extern void func_097360(unsigned int color);
extern void func_099138(short x, short y, const char *text, float sx, float sy);
extern int sprintf(char *out, const char *format, ...);

extern int D_0019AEA0;
extern int D_001BD4C8[2];
extern int D_001BD4D0;
extern int D_001BD4D4;
extern const char D_001D03E8[];
extern const int D_001D03F0[2];
extern const int D_001D03F8[2];
extern const int D_001D0400[2];
extern const int D_001D0408[2];
extern const int D_001D0410[2];
extern const int D_001D0418[2];
extern const int D_001D0420[2];

void func_125348(void)
{
    int active;
    int slot;
    int *alpha;
    unsigned int i;
    Box box;
    char text[32];

    active = func_112E00() == 2;
    if (active) {
        slot = D_0019AEA0;
        alpha = &D_001BD4C8[slot];
        if (*alpha != 0) {
            func_097540(slot, 0);
            func_09DAF0(0x55C, 0, 0, 0, (*alpha << 24) | 0xFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
            for (i = 0; i < 2; i++) {
                box.left = D_001D03F0[i];
                box.right = D_001D03F8[i];
                box.top = D_001D0400[i];
                box.bottom = D_001D0408[i];
                func_09ABA0(box.left - 2, box.top - 2, box.right + 2, box.bottom + 2,
                            (D_001D0410[i] & 0xFFFFFF) | (D_001BD4C8[i] << 24));
            }
            func_09BBC8(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFF);
            func_097360(0xFFFFFFFF);
            sprintf(text, D_001D03E8, D_001BD4D0);
            func_099138(D_001D0418[0], D_001D0420[0], text, 1.0f, 1.0f);
            sprintf(text, D_001D03E8, D_001BD4D4);
            func_099138(D_001D0418[1], D_001D0420[1], text, 1.0f, 1.0f);
            func_097360(0xFFFFFFFF);
        }
    }
}
