/* RAC5 role
 * Symbol: func_09EF10
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_00240510.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_001527D8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_016A10 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_09DBD8 runs last.
 * Evidence: func_06C6A8 and func_06C700 return the button masks that are
 *   tested. func_096530 plays a sound by index and func_09D0C8 records the
 *   requested mode. The selected entry comes from func_09AA50, and its second
 *   word is stored in D_0017D890. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x09FB48
 */

/* LEVEL_15.REL:0x09FB48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_001527D8;
extern int D_0017D890;
extern char D_00240510[];

extern Pane *func_09AA50(char *p);
extern unsigned int func_06C700(int pad);
extern unsigned int func_06C6A8(int pad);
extern int func_096530(int n);
extern void func_016A10(int a, int b);
extern int func_09D0C8(int n);
extern void func_09EE98(char *a0);
extern int func_099CF0(char *p, unsigned int buttons);
extern void func_09DBD8(void);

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

void func_09EF10(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_09AA50(D_00240510);
    pressed = func_06C700(0x6B10);
    held = func_06C6A8(0x6B10);
    if (held & 0x200) {
        D_001527D8 = D_001527D8 + (0.10000001f * STEP);
        WrapRange(&D_001527D8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_001527D8 = D_001527D8 - (0.10000001f * STEP);
        WrapRange(&D_001527D8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_096530(0);
        func_096530(7);
        func_016A10(4, 0);
    } else if (pressed & 0x1000) {
        func_096530(0);
        func_096530(7);
        func_09D0C8(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_09EE98((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_0017D890 = v;
            }
        }
    } else {
        func_099CF0(D_00240510, pressed);
    }
    func_09DBD8();
}
