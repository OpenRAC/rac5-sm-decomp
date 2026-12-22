/* RAC5 role
 * Symbol: func_0B2130
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0A9458 returns the selected list entry, func_0A50B0 plays a
 *   sound by index, func_0261F8 stores the chosen number in D_001A1AF8 and
 *   func_018C18 receives it. The purpose of func_0B1850 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B2130; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B2130 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001AD078;
extern int D_001AD070;
extern int D_001D04A0;
extern int D_001A1AF8;
extern int D_001ACFE0;
extern int D_001ACFE4;
extern int D_001ACFE8;
extern int D_001ACFFC;
extern char D_00276FC0[];
extern char D_001AAAB0[];
extern void func_0B1850(void);
extern int func_0A9458(void *list);
extern unsigned int func_0795B8(int value);
extern int func_0A50B0(int index);
extern int func_0261A8(void);
extern int func_0ABFA8(void);
extern unsigned char func_025160(unsigned int index);
extern void func_0261F8(unsigned int value);
extern int func_0261D0(void);
extern int func_018C18(int a0, int a1);
extern void func_018B98(int state, int arg);
extern int func_0A86F8(void *o, int arg);
extern void func_0A1388(void *cursor);

static __inline__ int Ready(void)
{
    return D_001AD070 >= 10;
}

void func_0B2130(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001AD078) return;
    func_0B1850();
    s0 = (Sel *)func_0A9458(D_00276FC0);
    btn = func_0795B8(1);
    if (btn & 8) {
        if (Ready()) {
            func_0A50B0(0);
            func_0261A8();
            func_018B98(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0A50B0(0);
refuse:
            func_0A50B0(7);
            if (!func_0ABFA8()) {
                func_0261A8();
                func_018B98(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0A50B0(1);
            a = s0->wD0;
            if (a == D_001D04A0) goto refuse;
            if (a == 6) {
                if (D_001D04A0 == 0x17) goto refuse;
                if (func_025160(0x17)) func_0261F8(0x17);
                else func_0261F8(s0->wD0);
            } else {
                func_0261F8(a);
            }
            if (!func_0261D0()) func_018C18(D_001A1AF8, 1);
            else func_018B98(4, 0);
        }
    } else {
        func_0A86F8(D_00276FC0, btn);
    }
    func_0A1388(D_001AAAB0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001ACFFC = sel;
            if (D_001ACFE0 != sel) {
                if (D_001ACFE4 == 1) D_001ACFE0 = sel;
                else D_001ACFE4 = D_001ACFE4 - 1;
            } else {
                if (D_001ACFE4 < D_001ACFE8) D_001ACFE4 = D_001ACFE4 + 1;
            }
        }
    }
}
