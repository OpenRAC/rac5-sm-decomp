/* RAC5 role
 * Symbol: func_0BE6B0
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_00343B50.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_002161D8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_01A590 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0BD378 runs last.
 * Evidence: func_087E20 and func_087E78 return the button masks that are
 *   tested. func_0B5E08 plays a sound by index and func_0BC868 records the
 *   requested mode. The selected entry comes from func_0BA1F0, and its second
 *   word is stored in D_00250590. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0BF398
 */

/* LEVEL_03.REL:0x0BF398 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_002161D8;
extern int D_00250590;
extern char D_00343B50[];

extern Pane *func_0BA1F0(char *p);
extern unsigned int func_087E78(int pad);
extern unsigned int func_087E20(int pad);
extern int func_0B5E08(int n);
extern void func_01A590(int a, int b);
extern int func_0BC868(int n);
extern void func_0BE638(char *a0);
extern int func_0B9490(char *p, unsigned int buttons);
extern void func_0BD378(void);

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

void func_0BE6B0(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0BA1F0(D_00343B50);
    pressed = func_087E78(0x6B10);
    held = func_087E20(0x6B10);
    if (held & 0x200) {
        D_002161D8 = D_002161D8 + (0.10000001f * STEP);
        WrapRange(&D_002161D8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_002161D8 = D_002161D8 - (0.10000001f * STEP);
        WrapRange(&D_002161D8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0B5E08(0);
        func_0B5E08(7);
        func_01A590(4, 0);
    } else if (pressed & 0x1000) {
        func_0B5E08(0);
        func_0B5E08(7);
        func_0BC868(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0BE638((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_00250590 = v;
            }
        }
    } else {
        func_0B9490(D_00343B50, pressed);
    }
    func_0BD378();
}
