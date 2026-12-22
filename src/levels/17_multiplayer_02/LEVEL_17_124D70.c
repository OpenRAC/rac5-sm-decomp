/* RAC5 role
 * Symbol: func_124D70
 * Name: DrawTwoScoreBoxes
 * Kind: descriptive
 * Subsystem: Interface / Multiplayer
 * Confidence: medium
 * Behavior: When the game mode is 2 and the fade value of the current slot
 *   is not zero, draws a full overlay with that fade as alpha, then a frame of
 *   two pixels around each of two boxes with its own colour and alpha. It then
 *   prints one number at each of the two text positions. The function takes
 *   and returns nothing.
 * Evidence: func_112590 returns the value compared with 2, D_0018E4A0
 *   selects the slot, D_001C3870 to D_001C3890 hold the box edges and colours,
 *   and sprintf formats D_001B0AC8 and D_001B0ACC with one format string
 *   before func_098630 draws each text. The meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x124D70; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x124D70 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

extern unsigned int func_112590(void);
extern void func_096A38(unsigned int mode, float *offset);
extern void func_09CFE8(int id, int x, int y, int flags, unsigned int color, float sx, float sy, float u, float v);
extern void func_09A098(short x, short y, short right, short bottom, unsigned int color);
extern void func_09B0C0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);
extern void func_096858(unsigned int color);
extern void func_098630(short x, short y, const char *text, float sx, float sy);
extern int sprintf(char *out, const char *format, ...);

extern int D_0018E4A0;
extern int D_001B0AC0[2];
extern int D_001B0AC8;
extern int D_001B0ACC;
extern const char D_001C3868[];
extern const int D_001C3870[2];
extern const int D_001C3878[2];
extern const int D_001C3880[2];
extern const int D_001C3888[2];
extern const int D_001C3890[2];
extern const int D_001C3898[2];
extern const int D_001C38A0[2];

void func_124D70(void)
{
    int active;
    int slot;
    int *alpha;
    unsigned int i;
    Box box;
    char text[32];

    active = func_112590() == 2;
    if (active) {
        slot = D_0018E4A0;
        alpha = &D_001B0AC0[slot];
        if (*alpha != 0) {
            func_096A38(slot, 0);
            func_09CFE8(0x55C, 0, 0, 0, (*alpha << 24) | 0xFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
            for (i = 0; i < 2; i++) {
                box.left = D_001C3870[i];
                box.right = D_001C3878[i];
                box.top = D_001C3880[i];
                box.bottom = D_001C3888[i];
                func_09A098(box.left - 2, box.top - 2, box.right + 2, box.bottom + 2,
                            (D_001C3890[i] & 0xFFFFFF) | (D_001B0AC0[i] << 24));
            }
            func_09B0C0(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFF);
            func_096858(0xFFFFFFFF);
            sprintf(text, D_001C3868, D_001B0AC8);
            func_098630(D_001C3898[0], D_001C38A0[0], text, 1.0f, 1.0f);
            sprintf(text, D_001C3868, D_001B0ACC);
            func_098630(D_001C3898[1], D_001C38A0[1], text, 1.0f, 1.0f);
            func_096858(0xFFFFFFFF);
        }
    }
}
