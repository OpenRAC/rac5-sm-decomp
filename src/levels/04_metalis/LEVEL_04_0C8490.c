/* RAC5 role
 * Symbol: func_0C8490
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0BFBE8 returns the selected list entry, func_0BB828 plays a
 *   sound by index, func_028478 stores the chosen number in D_0020D14C and
 *   func_01A528 receives it. The purpose of func_0C7BB0 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C8490; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C8490 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_002184C0;
extern int D_002184B8;
extern int D_00234170;
extern int D_0020D14C;
extern int D_00218428;
extern int D_0021842C;
extern int D_00218430;
extern int D_00218444;
extern char D_00343880[];
extern char D_00215EF0[];
extern void func_0C7BB0(void);
extern int func_0BFBE8(void *list);
extern unsigned int func_08B2B8(int value);
extern int func_0BB828(int index);
extern int func_028428(void);
extern int func_0C2338(void);
extern unsigned char func_027310(unsigned int index);
extern void func_028478(unsigned int value);
extern int func_028450(void);
extern int func_01A528(int a0, int a1);
extern void func_01A4A8(int state, int arg);
extern int func_0BEE88(void *o, int arg);
extern void func_0B7FD0(void *cursor);

static __inline__ int Ready(void)
{
    return D_002184B8 >= 10;
}

void func_0C8490(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_002184C0) return;
    func_0C7BB0();
    s0 = (Sel *)func_0BFBE8(D_00343880);
    btn = func_08B2B8(1);
    if (btn & 8) {
        if (Ready()) {
            func_0BB828(0);
            func_028428();
            func_01A4A8(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0BB828(0);
refuse:
            func_0BB828(7);
            if (!func_0C2338()) {
                func_028428();
                func_01A4A8(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0BB828(1);
            a = s0->wD0;
            if (a == D_00234170) goto refuse;
            if (a == 6) {
                if (D_00234170 == 0x17) goto refuse;
                if (func_027310(0x17)) func_028478(0x17);
                else func_028478(s0->wD0);
            } else {
                func_028478(a);
            }
            if (!func_028450()) func_01A528(D_0020D14C, 1);
            else func_01A4A8(4, 0);
        }
    } else {
        func_0BEE88(D_00343880, btn);
    }
    func_0B7FD0(D_00215EF0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00218444 = sel;
            if (D_00218428 != sel) {
                if (D_0021842C == 1) D_00218428 = sel;
                else D_0021842C = D_0021842C - 1;
            } else {
                if (D_0021842C < D_00218430) D_0021842C = D_0021842C + 1;
            }
        }
    }
}
