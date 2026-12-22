/* RAC5 role
 * Symbol: func_0C2A60
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0BA1F0 returns the selected list entry, func_0B5E08 plays a
 *   sound by index, func_0287C8 stores the chosen number in D_0020C64C and
 *   func_01A610 receives it. The purpose of func_0C2180 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C2A60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C2A60 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00217680;
extern int D_00217678;
extern int D_002336F0;
extern int D_0020C64C;
extern int D_002175E8;
extern int D_002175EC;
extern int D_002175F0;
extern int D_00217604;
extern char D_00343F00[];
extern char D_002150B0[];
extern void func_0C2180(void);
extern int func_0BA1F0(void *list);
extern unsigned int func_087E78(int value);
extern int func_0B5E08(int index);
extern int func_028778(void);
extern int func_0BC908(void);
extern unsigned char func_027560(unsigned int index);
extern void func_0287C8(unsigned int value);
extern int func_0287A0(void);
extern int func_01A610(int a0, int a1);
extern void func_01A590(int state, int arg);
extern int func_0B9490(void *o, int arg);
extern void func_0B2808(void *cursor);

static __inline__ int Ready(void)
{
    return D_00217678 >= 10;
}

void func_0C2A60(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00217680) return;
    func_0C2180();
    s0 = (Sel *)func_0BA1F0(D_00343F00);
    btn = func_087E78(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B5E08(0);
            func_028778();
            func_01A590(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B5E08(0);
refuse:
            func_0B5E08(7);
            if (!func_0BC908()) {
                func_028778();
                func_01A590(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B5E08(1);
            a = s0->wD0;
            if (a == D_002336F0) goto refuse;
            if (a == 6) {
                if (D_002336F0 == 0x17) goto refuse;
                if (func_027560(0x17)) func_0287C8(0x17);
                else func_0287C8(s0->wD0);
            } else {
                func_0287C8(a);
            }
            if (!func_0287A0()) func_01A610(D_0020C64C, 1);
            else func_01A590(4, 0);
        }
    } else {
        func_0B9490(D_00343F00, btn);
    }
    func_0B2808(D_002150B0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00217604 = sel;
            if (D_002175E8 != sel) {
                if (D_002175EC == 1) D_002175E8 = sel;
                else D_002175EC = D_002175EC - 1;
            } else {
                if (D_002175EC < D_002175F0) D_002175EC = D_002175EC + 1;
            }
        }
    }
}
