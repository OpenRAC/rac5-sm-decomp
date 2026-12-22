/* RAC5 role
 * Symbol: func_0A32C0
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_09AA50 returns the selected list entry, func_096530 plays a
 *   sound by index, func_022588 stores the chosen number in D_00148C4C and
 *   func_016A90 receives it. The purpose of func_0A29E0 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A32C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0A32C0 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00153C80;
extern int D_00153C78;
extern int D_0016EF70;
extern int D_00148C4C;
extern int D_00153BE8;
extern int D_00153BEC;
extern int D_00153BF0;
extern int D_00153C04;
extern char D_002408C0[];
extern char D_001516B0[];
extern void func_0A29E0(void);
extern int func_09AA50(void *list);
extern unsigned int func_06C700(int value);
extern int func_096530(int index);
extern int func_022538(void);
extern int func_09D168(void);
extern unsigned char func_021670(unsigned int index);
extern void func_022588(unsigned int value);
extern int func_022560(void);
extern int func_016A90(int a0, int a1);
extern void func_016A10(int state, int arg);
extern int func_099CF0(void *o, int arg);
extern void func_0932E8(void *cursor);

static __inline__ int Ready(void)
{
    return D_00153C78 >= 10;
}

void func_0A32C0(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00153C80) return;
    func_0A29E0();
    s0 = (Sel *)func_09AA50(D_002408C0);
    btn = func_06C700(1);
    if (btn & 8) {
        if (Ready()) {
            func_096530(0);
            func_022538();
            func_016A10(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_096530(0);
refuse:
            func_096530(7);
            if (!func_09D168()) {
                func_022538();
                func_016A10(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_096530(1);
            a = s0->wD0;
            if (a == D_0016EF70) goto refuse;
            if (a == 6) {
                if (D_0016EF70 == 0x17) goto refuse;
                if (func_021670(0x17)) func_022588(0x17);
                else func_022588(s0->wD0);
            } else {
                func_022588(a);
            }
            if (!func_022560()) func_016A90(D_00148C4C, 1);
            else func_016A10(4, 0);
        }
    } else {
        func_099CF0(D_002408C0, btn);
    }
    func_0932E8(D_001516B0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00153C04 = sel;
            if (D_00153BE8 != sel) {
                if (D_00153BEC == 1) D_00153BE8 = sel;
                else D_00153BEC = D_00153BEC - 1;
            } else {
                if (D_00153BEC < D_00153BF0) D_00153BEC = D_00153BEC + 1;
            }
        }
    }
}
