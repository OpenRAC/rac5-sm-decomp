/* RAC5 role
 * Symbol: func_0B9A18
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0B11A0 returns the selected list entry, func_0ACDE8 plays a
 *   sound by index, func_026540 stores the chosen number in D_001C73CC and
 *   func_0193B8 receives it. The purpose of func_0B9138 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B9A18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B9A18 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001D2400;
extern int D_001D23F8;
extern int D_001ED970;
extern int D_001C73CC;
extern int D_001D2368;
extern int D_001D236C;
extern int D_001D2370;
extern int D_001D2384;
extern char D_002FA4C0[];
extern char D_001CFE30[];
extern void func_0B9138(void);
extern int func_0B11A0(void *list);
extern unsigned int func_07DEE0(int value);
extern int func_0ACDE8(int index);
extern int func_0264F0(void);
extern int func_0B38C0(void);
extern unsigned char func_0253D8(unsigned int index);
extern void func_026540(unsigned int value);
extern int func_026518(void);
extern int func_0193B8(int a0, int a1);
extern void func_019338(int state, int arg);
extern int func_0B0440(void *o, int arg);
extern void func_0A9800(void *cursor);

static __inline__ int Ready(void)
{
    return D_001D23F8 >= 10;
}

void func_0B9A18(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001D2400) return;
    func_0B9138();
    s0 = (Sel *)func_0B11A0(D_002FA4C0);
    btn = func_07DEE0(1);
    if (btn & 8) {
        if (Ready()) {
            func_0ACDE8(0);
            func_0264F0();
            func_019338(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0ACDE8(0);
refuse:
            func_0ACDE8(7);
            if (!func_0B38C0()) {
                func_0264F0();
                func_019338(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0ACDE8(1);
            a = s0->wD0;
            if (a == D_001ED970) goto refuse;
            if (a == 6) {
                if (D_001ED970 == 0x17) goto refuse;
                if (func_0253D8(0x17)) func_026540(0x17);
                else func_026540(s0->wD0);
            } else {
                func_026540(a);
            }
            if (!func_026518()) func_0193B8(D_001C73CC, 1);
            else func_019338(4, 0);
        }
    } else {
        func_0B0440(D_002FA4C0, btn);
    }
    func_0A9800(D_001CFE30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001D2384 = sel;
            if (D_001D2368 != sel) {
                if (D_001D236C == 1) D_001D2368 = sel;
                else D_001D236C = D_001D236C - 1;
            } else {
                if (D_001D236C < D_001D2370) D_001D236C = D_001D236C + 1;
            }
        }
    }
}
