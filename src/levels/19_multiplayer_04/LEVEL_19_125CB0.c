/* RAC5 role
 * Symbol: func_125CB0
 * Name: DrawTwoScoreBoxes
 * Kind: descriptive
 * Subsystem: Interface / Multiplayer
 * Confidence: medium
 * Behavior: When the game mode is 2 and the fade value of the current slot
 *   is not zero, draws a full overlay with that fade as alpha, then a frame of
 *   two pixels around each of two boxes with its own colour and alpha. It then
 *   prints one number at each of the two text positions. The function takes
 *   and returns nothing.
 * Evidence: func_1135A8 returns the value compared with 2, D_0019C020
 *   selects the slot, D_001D15F0 to D_001D1610 hold the box edges and colours,
 *   and sprintf formats D_001BE648 and D_001BE64C with one format string
 *   before func_0989C8 draws each text. The meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x125CB0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x125CB0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

extern unsigned int func_1135A8(void);
extern void func_096DD0(unsigned int mode, float *offset);
extern void func_09D380(int id, int x, int y, int flags, unsigned int color, float sx, float sy, float u, float v);
extern void func_09A430(short x, short y, short right, short bottom, unsigned int color);
extern void func_09B458(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);
extern void func_096BF0(unsigned int color);
extern void func_0989C8(short x, short y, const char *text, float sx, float sy);
extern int sprintf(char *out, const char *format, ...);

extern int D_0019C020;
extern int D_001BE640[2];
extern int D_001BE648;
extern int D_001BE64C;
extern const char D_001D15E8[];
extern const int D_001D15F0[2];
extern const int D_001D15F8[2];
extern const int D_001D1600[2];
extern const int D_001D1608[2];
extern const int D_001D1610[2];
extern const int D_001D1618[2];
extern const int D_001D1620[2];

void func_125CB0(void)
{
    int active;
    int slot;
    int *alpha;
    unsigned int i;
    Box box;
    char text[32];

    active = func_1135A8() == 2;
    if (active) {
        slot = D_0019C020;
        alpha = &D_001BE640[slot];
        if (*alpha != 0) {
            func_096DD0(slot, 0);
            func_09D380(0x55C, 0, 0, 0, (*alpha << 24) | 0xFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
            for (i = 0; i < 2; i++) {
                box.left = D_001D15F0[i];
                box.right = D_001D15F8[i];
                box.top = D_001D1600[i];
                box.bottom = D_001D1608[i];
                func_09A430(box.left - 2, box.top - 2, box.right + 2, box.bottom + 2,
                            (D_001D1610[i] & 0xFFFFFF) | (D_001BE640[i] << 24));
            }
            func_09B458(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFF);
            func_096BF0(0xFFFFFFFF);
            sprintf(text, D_001D15E8, D_001BE648);
            func_0989C8(D_001D1618[0], D_001D1620[0], text, 1.0f, 1.0f);
            sprintf(text, D_001D15E8, D_001BE64C);
            func_0989C8(D_001D1618[1], D_001D1620[1], text, 1.0f, 1.0f);
            func_096BF0(0xFFFFFFFF);
        }
    }
}
