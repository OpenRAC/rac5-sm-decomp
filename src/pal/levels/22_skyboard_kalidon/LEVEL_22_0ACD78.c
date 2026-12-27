/* RAC5 role
 * Symbol: func_0ACD78
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_0027E890.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_0015CED8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_016E40 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0ABA40 runs last.
 * Evidence: func_0793E0 and func_079438 return the button masks that are
 *   tested. func_0A4570 plays a sound by index and func_0AAF30 records the
 *   requested mode. The selected entry comes from func_0A88B0, and its second
 *   word is stored in D_00187310. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0AD9F0
 */

/* LEVEL_22.REL:0x0AD9F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_0015CED8;
extern int D_00187310;
extern char D_0027E890[];

extern Pane *func_0A88B0(char *p);
extern unsigned int func_079438(int pad);
extern unsigned int func_0793E0(int pad);
extern int func_0A4570(int n);
extern void func_016E40(int a, int b);
extern int func_0AAF30(int n);
extern void func_0ACD00(char *a0);
extern int func_0A7B50(char *p, unsigned int buttons);
extern void func_0ABA40(void);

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

void func_0ACD78(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0A88B0(D_0027E890);
    pressed = func_079438(0x6B10);
    held = func_0793E0(0x6B10);
    if (held & 0x200) {
        D_0015CED8 = D_0015CED8 + (0.10000001f * STEP);
        WrapRange(&D_0015CED8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_0015CED8 = D_0015CED8 - (0.10000001f * STEP);
        WrapRange(&D_0015CED8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0A4570(0);
        func_0A4570(7);
        func_016E40(4, 0);
    } else if (pressed & 0x1000) {
        func_0A4570(0);
        func_0A4570(7);
        func_0AAF30(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0ACD00((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_00187310 = v;
            }
        }
    } else {
        func_0A7B50(D_0027E890, pressed);
    }
    func_0ABA40();
}
