/* RAC5 role
 * Symbol: func_0B5668
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_002FA110.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_001D0F58,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_019338 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0B4330 runs last.
 * Evidence: func_07DE88 and func_07DEE0 return the button masks that are
 *   tested. func_0ACDE8 plays a sound by index and func_0B3820 records the
 *   requested mode. The selected entry comes from func_0B11A0, and its second
 *   word is stored in D_00202B90. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B62E0
 */

/* LEVEL_23.REL:0x0B62E0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_001D0F58;
extern int D_00202B90;
extern char D_002FA110[];

extern Pane *func_0B11A0(char *p);
extern unsigned int func_07DEE0(int pad);
extern unsigned int func_07DE88(int pad);
extern int func_0ACDE8(int n);
extern void func_019338(int a, int b);
extern int func_0B3820(int n);
extern void func_0B55F0(char *a0);
extern int func_0B0440(char *p, unsigned int buttons);
extern void func_0B4330(void);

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

void func_0B5668(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0B11A0(D_002FA110);
    pressed = func_07DEE0(0x6B10);
    held = func_07DE88(0x6B10);
    if (held & 0x200) {
        D_001D0F58 = D_001D0F58 + (0.10000001f * STEP);
        WrapRange(&D_001D0F58, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_001D0F58 = D_001D0F58 - (0.10000001f * STEP);
        WrapRange(&D_001D0F58, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        func_019338(4, 0);
    } else if (pressed & 0x1000) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        func_0B3820(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0B55F0((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_00202B90 = v;
            }
        }
    } else {
        func_0B0440(D_002FA110, pressed);
    }
    func_0B4330();
}
