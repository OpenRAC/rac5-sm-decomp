/* RAC5 role
 * Symbol: func_0ADD58
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_00276C10.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_001ABBD8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_018B98 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0ACA20 runs last.
 * Evidence: func_079508 and func_0795B8 return the button masks that are
 *   tested. func_0A50B0 plays a sound by index and func_0ABF08 records the
 *   requested mode. The selected entry comes from func_0A9458, and its second
 *   word is stored in D_001E4660. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0AE9D8
 */

/* LEVEL_16.REL:0x0AE9D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_001ABBD8;
extern int D_001E4660;
extern char D_00276C10[];

extern Pane *func_0A9458(char *p);
extern unsigned int func_0795B8(int pad);
extern unsigned int func_079508(int pad);
extern int func_0A50B0(int n);
extern void func_018B98(int a, int b);
extern int func_0ABF08(int n);
extern void func_0ADCE0(char *a0);
extern int func_0A86F8(char *p, unsigned int buttons);
extern void func_0ACA20(void);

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

void func_0ADD58(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0A9458(D_00276C10);
    pressed = func_0795B8(0x6B10);
    held = func_079508(0x6B10);
    if (held & 0x200) {
        D_001ABBD8 = D_001ABBD8 + (0.10000001f * STEP);
        WrapRange(&D_001ABBD8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_001ABBD8 = D_001ABBD8 - (0.10000001f * STEP);
        WrapRange(&D_001ABBD8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_018B98(4, 0);
    } else if (pressed & 0x1000) {
        func_0A50B0(0);
        func_0A50B0(7);
        func_0ABF08(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0ADCE0((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_001E4660 = v;
            }
        }
    } else {
        func_0A86F8(D_00276C10, pressed);
    }
    func_0ACA20();
}
