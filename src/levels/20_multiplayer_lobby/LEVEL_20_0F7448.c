/* RAC5 role
 * Symbol: func_0F7448
 * Name: DrawTwoScoreBoxes
 * Kind: descriptive
 * Subsystem: Interface / Multiplayer
 * Confidence: medium
 * Behavior: When the game mode is 2 and the fade value of the current slot
 *   is not zero, draws a full overlay with that fade as alpha, then a frame of
 *   two pixels around each of two boxes with its own colour and alpha. It then
 *   prints one number at each of the two text positions. The function takes
 *   and returns nothing.
 * Evidence: func_0E5970 returns the value compared with 2, D_000FD588
 *   selects the slot, D_00131460 to D_00131480 hold the box edges and colours,
 *   and sprintf formats D_0011FB70 and D_0011FB74 with one format string
 *   before func_083830 draws each text. The meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F7448; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F7448 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

extern unsigned int func_0E5970(void);
extern void func_081C38(unsigned int mode, float *offset);
extern void func_0881E8(int id, int x, int y, int flags, unsigned int color, float sx, float sy, float u, float v);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern void func_0862C0(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);
extern void func_081A58(unsigned int color);
extern void func_083830(short x, short y, const char *text, float sx, float sy);
extern int sprintf(char *out, const char *format, ...);

extern int D_000FD588;
extern int D_0011FB68[2];
extern int D_0011FB70;
extern int D_0011FB74;
extern const char D_00131458[];
extern const int D_00131460[2];
extern const int D_00131468[2];
extern const int D_00131470[2];
extern const int D_00131478[2];
extern const int D_00131480[2];
extern const int D_00131488[2];
extern const int D_00131490[2];

void func_0F7448(void)
{
    int active;
    int slot;
    int *alpha;
    unsigned int i;
    Box box;
    char text[32];

    active = func_0E5970() == 2;
    if (active) {
        slot = D_000FD588;
        alpha = &D_0011FB68[slot];
        if (*alpha != 0) {
            func_081C38(slot, 0);
            func_0881E8(0x55C, 0, 0, 0, (*alpha << 24) | 0xFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
            for (i = 0; i < 2; i++) {
                box.left = D_00131460[i];
                box.right = D_00131468[i];
                box.top = D_00131470[i];
                box.bottom = D_00131478[i];
                func_085298(box.left - 2, box.top - 2, box.right + 2, box.bottom + 2,
                            (D_00131480[i] & 0xFFFFFF) | (D_0011FB68[i] << 24));
            }
            func_0862C0(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFF);
            func_081A58(0xFFFFFFFF);
            sprintf(text, D_00131458, D_0011FB70);
            func_083830(D_00131488[0], D_00131490[0], text, 1.0f, 1.0f);
            sprintf(text, D_00131458, D_0011FB74);
            func_083830(D_00131488[1], D_00131490[1], text, 1.0f, 1.0f);
            func_081A58(0xFFFFFFFF);
        }
    }
}
