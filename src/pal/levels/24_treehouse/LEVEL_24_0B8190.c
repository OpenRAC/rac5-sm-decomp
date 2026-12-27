/* RAC5 role
 * Symbol: func_0B8190
 * Name: UpdateModelPreviewInput
 * Kind: inferred
 * Subsystem: Menu / Input
 * Confidence: medium
 * Behavior: Handles one frame of pad input for the menu list D_002F4B90.
 *   Held bits 0x200 and 0x100 add or subtract 0.1 from the angle D_001CE7D8,
 *   which is wrapped to the range -pi to pi. Pressed bit 8 plays two sounds
 *   and calls func_018E18 with 4 and 0, bit 0x1000 plays the sounds and
 *   requests mode 3, bit 0x4000 applies the selected entry, and any other
 *   input goes to the list. func_0B6E58 runs last.
 * Evidence: func_081268 and func_0812C0 return the button masks that are
 *   tested. func_0AF8B0 plays a sound by index and func_0B6348 records the
 *   requested mode. The selected entry comes from func_0B3C98, and its second
 *   word is stored in D_00201610. The exact menu name is not established.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B8E18
 */

/* LEVEL_24.REL:0x0B8E18 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad0[0xD0];
    int wD0;
    char padD4[4];
    int wD8;
} Pane;

extern float D_001CE7D8;
extern int D_00201610;
extern char D_002F4B90[];

extern Pane *func_0B3C98(char *p);
extern unsigned int func_0812C0(int pad);
extern unsigned int func_081268(int pad);
extern int func_0AF8B0(int n);
extern void func_018E18(int a, int b);
extern int func_0B6348(int n);
extern void func_0B8118(char *a0);
extern int func_0B2F38(char *p, unsigned int buttons);
extern void func_0B6E58(void);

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

void func_0B8190(void)
{
    Pane *pane;
    unsigned int pressed;
    unsigned int held;
    int v;

    pane = func_0B3C98(D_002F4B90);
    pressed = func_0812C0(0x6B10);
    held = func_081268(0x6B10);
    if (held & 0x200) {
        D_001CE7D8 = D_001CE7D8 + (0.10000001f * STEP);
        WrapRange(&D_001CE7D8, -3.1415927f, 3.1415927f);
    } else if (held & 0x100) {
        D_001CE7D8 = D_001CE7D8 - (0.10000001f * STEP);
        WrapRange(&D_001CE7D8, -3.1415927f, 3.1415927f);
    }
    if (pressed & 8) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        func_018E18(4, 0);
    } else if (pressed & 0x1000) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        func_0B6348(3);
    } else if (pressed & 0x4000) {
        if (pane != 0 && pane->wD0 != 0) {
            func_0B8118((char *)pane->wD0);
            v = pane->wD8;
            if (v != 0) {
                D_00201610 = v;
            }
        }
    } else {
        func_0B2F38(D_002F4B90, pressed);
    }
    func_0B6E58();
}
