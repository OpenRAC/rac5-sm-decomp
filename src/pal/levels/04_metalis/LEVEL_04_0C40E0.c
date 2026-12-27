/* RAC5 role
 * Symbol: func_0C40E0
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_003434D0.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_00217018,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_01A4A8 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0C2DA8 runs last.
 * Evidence: func_08B260 and func_08B2B8 return the button masks that are
 *   tested. func_0BB828 plays a sound by index and func_0C2298 records the
 *   requested mode. The selected entry comes from func_0BFBE8, and its second
 *   word is stored in D_0024FF20. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C4DC8
 */

/* LEVEL_04.REL:0x0C4DC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_00217018;
extern int D_0024FF20;
extern char D_003434D0[];

extern Pane *func_0BFBE8(char *p);
extern unsigned int func_08B2B8(int pad);
extern unsigned int func_08B260(int pad);
extern int func_0BB828(int n);
extern void func_01A4A8(int a, int b);
extern int func_0C2298(int n);
extern void func_0C4068(char *a0);
extern int func_0BEE88(char *p, unsigned int buttons);
extern void func_0C2DA8(void);

static __inline__ float WrapRange(float *p, float min, float max)
{
    float a = *p;

    if (a < min) {
        a = *p = max - (min - a);
    } else if (a > max) {
        a = *p = (a - max) + min;
    }
    return a;
}

void func_0C40E0(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0BFBE8(D_003434D0);
    pressed = func_08B2B8(0x6B10);
    held = func_08B260(0x6B10);
    if (held & 0x200) {
        D_00217018 = D_00217018 + (0.10000001f * STEP);
        WrapRange(&D_00217018, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_00217018 = D_00217018 - (0.10000001f * STEP);
        WrapRange(&D_00217018, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0BB828(0);
        func_0BB828(7);
        func_01A4A8(4, 0);
    } else if (pressed & 0x1000) {
        func_0BB828(0);
        func_0BB828(7);
        func_0C2298(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0C4068((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_0024FF20 = v;
            }
        }
    } else {
        func_0BEE88(D_003434D0, pressed);
    }
    func_0C2DA8();
}
