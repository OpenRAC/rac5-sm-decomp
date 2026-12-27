/* RAC5 role
 * Symbol: func_0BFC18
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_003320D0.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_00206B58,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_019EA8 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0BE8E0 runs last.
 * Evidence: func_088330 and func_088388 return the button masks that are
 *   tested. func_0B71F8 plays a sound by index and func_0BDDD0 records the
 *   requested mode. The selected entry comes from func_0BB750, and its second
 *   word is stored in D_0023EB10. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C0900
 */

/* LEVEL_10.REL:0x0C0900 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_00206B58;
extern int D_0023EB10;
extern char D_003320D0[];

extern Pane *func_0BB750(char *p);
extern unsigned int func_088388(int pad);
extern unsigned int func_088330(int pad);
extern int func_0B71F8(int n);
extern void func_019EA8(int a, int b);
extern int func_0BDDD0(int n);
extern void func_0BFBA0(char *a0);
extern int func_0BA9F0(char *p, unsigned int buttons);
extern void func_0BE8E0(void);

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

void func_0BFC18(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0BB750(D_003320D0);
    pressed = func_088388(0x6B10);
    held = func_088330(0x6B10);
    if (held & 0x200) {
        D_00206B58 = D_00206B58 + (0.10000001f * STEP);
        WrapRange(&D_00206B58, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_00206B58 = D_00206B58 - (0.10000001f * STEP);
        WrapRange(&D_00206B58, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0B71F8(0);
        func_0B71F8(7);
        func_019EA8(4, 0);
    } else if (pressed & 0x1000) {
        func_0B71F8(0);
        func_0B71F8(7);
        func_0BDDD0(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0BFBA0((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_0023EB10 = v;
            }
        }
    } else {
        func_0BA9F0(D_003320D0, pressed);
    }
    func_0BE8E0();
}
