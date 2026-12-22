/* RAC5 role
 * Symbol: func_124400
 * Name: DrawTwoScoreBoxes
 * Kind: descriptive
 * Subsystem: Interface / Multiplayer
 * Confidence: medium
 * Behavior: When the game mode is 2 and the fade value of the current slot
 *   is not zero, draws a full overlay with that fade as alpha, then a frame of
 *   two pixels around each of two boxes with its own colour and alpha. It then
 *   prints one number at each of the two text positions. The function takes
 *   and returns nothing.
 * Evidence: func_111BB8 returns the value compared with 2, D_0019C320
 *   selects the slot, D_001D1970 to D_001D1990 hold the box edges and colours,
 *   and sprintf formats D_001BE950 and D_001BE954 with one format string
 *   before func_098148 draws each text. The meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x124400; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x124400 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

extern unsigned int func_111BB8(void);
extern void func_096550(unsigned int mode, float *offset);
extern void func_09CB00(int id, int x, int y, int flags, unsigned int color, float sx, float sy, float u, float v);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09ABD8(int index, short a, short b, unsigned short c, unsigned short d, unsigned int color);
extern void func_096370(unsigned int color);
extern void func_098148(short x, short y, const char *text, float sx, float sy);
extern int sprintf(char *out, const char *format, ...);

extern int D_0019C320;
extern int D_001BE948[2];
extern int D_001BE950;
extern int D_001BE954;
extern const char D_001D1968[];
extern const int D_001D1970[2];
extern const int D_001D1978[2];
extern const int D_001D1980[2];
extern const int D_001D1988[2];
extern const int D_001D1990[2];
extern const int D_001D1998[2];
extern const int D_001D19A0[2];

void func_124400(void)
{
    int active;
    int slot;
    int *alpha;
    unsigned int i;
    Box box;
    char text[32];

    active = func_111BB8() == 2;
    if (active) {
        slot = D_0019C320;
        alpha = &D_001BE948[slot];
        if (*alpha != 0) {
            func_096550(slot, 0);
            func_09CB00(0x55C, 0, 0, 0, (*alpha << 24) | 0xFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
            for (i = 0; i < 2; i++) {
                box.left = D_001D1970[i];
                box.right = D_001D1978[i];
                box.top = D_001D1980[i];
                box.bottom = D_001D1988[i];
                func_099BB0(box.left - 2, box.top - 2, box.right + 2, box.bottom + 2,
                            (D_001D1990[i] & 0xFFFFFF) | (D_001BE948[i] << 24));
            }
            func_09ABD8(0x11, 0x1C3, 0x1C, 0x2E, 0x28, 0xFFFFFFFF);
            func_096370(0xFFFFFFFF);
            sprintf(text, D_001D1968, D_001BE950);
            func_098148(D_001D1998[0], D_001D19A0[0], text, 1.0f, 1.0f);
            sprintf(text, D_001D1968, D_001BE954);
            func_098148(D_001D1998[1], D_001D19A0[1], text, 1.0f, 1.0f);
            func_096370(0xFFFFFFFF);
        }
    }
}
