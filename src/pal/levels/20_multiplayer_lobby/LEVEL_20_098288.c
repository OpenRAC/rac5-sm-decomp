/* RAC5 role
 * Symbol: func_098288
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_0019A450.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_0010E2B8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_016950 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_096F50 runs last.
 * Evidence: func_067178 and func_067228 return the button masks that are
 *   tested. func_08F6B0 plays a sound by index and func_096438 records the
 *   requested mode. The selected entry comes from func_093988, and its second
 *   word is stored in D_0013BFE0. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x098E98
 */

/* LEVEL_20.REL:0x098E98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_0010E2B8;
extern int D_0013BFE0;
extern char D_0019A450[];

extern Pane *func_093988(char *p);
extern unsigned int func_067228(int pad);
extern unsigned int func_067178(int pad);
extern int func_08F6B0(int n);
extern void func_016950(int a, int b);
extern int func_096438(int n);
extern void func_098210(char *a0);
extern int func_092C28(char *p, unsigned int buttons);
extern void func_096F50(void);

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

void func_098288(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_093988(D_0019A450);
    pressed = func_067228(0x6B10);
    held = func_067178(0x6B10);
    if (held & 0x200) {
        D_0010E2B8 = D_0010E2B8 + (0.10000001f * STEP);
        WrapRange(&D_0010E2B8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_0010E2B8 = D_0010E2B8 - (0.10000001f * STEP);
        WrapRange(&D_0010E2B8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_08F6B0(0);
        func_08F6B0(7);
        func_016950(4, 0);
    } else if (pressed & 0x1000) {
        func_08F6B0(0);
        func_08F6B0(7);
        func_096438(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_098210((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_0013BFE0 = v;
            }
        }
    } else {
        func_092C28(D_0019A450, pressed);
    }
    func_096F50();
}
