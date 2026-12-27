/* RAC5 role
 * Symbol: func_0BBB78
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_00310450.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_001E7958,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_019C18 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0BA840 runs last.
 * Evidence: func_084980 and func_0849D8 return the button masks that are
 *   tested. func_0B32D0 plays a sound by index and func_0B9D30 records the
 *   requested mode. The selected entry comes from func_0B76B8, and its second
 *   word is stored in D_0021CE90. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0BC860
 */

/* LEVEL_09.REL:0x0BC860 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_001E7958;
extern int D_0021CE90;
extern char D_00310450[];

extern Pane *func_0B76B8(char *p);
extern unsigned int func_0849D8(int pad);
extern unsigned int func_084980(int pad);
extern int func_0B32D0(int n);
extern void func_019C18(int a, int b);
extern int func_0B9D30(int n);
extern void func_0BBB00(char *a0);
extern int func_0B6958(char *p, unsigned int buttons);
extern void func_0BA840(void);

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

void func_0BBB78(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0B76B8(D_00310450);
    pressed = func_0849D8(0x6B10);
    held = func_084980(0x6B10);
    if (held & 0x200) {
        D_001E7958 = D_001E7958 + (0.10000001f * STEP);
        WrapRange(&D_001E7958, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_001E7958 = D_001E7958 - (0.10000001f * STEP);
        WrapRange(&D_001E7958, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0B32D0(0);
        func_0B32D0(7);
        func_019C18(4, 0);
    } else if (pressed & 0x1000) {
        func_0B32D0(0);
        func_0B32D0(7);
        func_0B9D30(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0BBB00((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_0021CE90 = v;
            }
        }
    } else {
        func_0B6958(D_00310450, pressed);
    }
    func_0BA840();
}
