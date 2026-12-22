/* RAC5 role
 * Symbol: func_0C2C78
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0BA408 returns the selected list entry, func_0B6020 plays a
 *   sound by index, func_0289D0 stores the chosen number in D_001F3FCC and
 *   func_01A8A8 receives it. The purpose of func_0C2398 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C2C78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C2C78 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001FF000;
extern int D_001FEFF8;
extern int D_0021A7F0;
extern int D_001F3FCC;
extern int D_001FEF68;
extern int D_001FEF6C;
extern int D_001FEF70;
extern int D_001FEF84;
extern char D_00329080[];
extern char D_001FCA30[];
extern void func_0C2398(void);
extern int func_0BA408(void *list);
extern unsigned int func_088020(int value);
extern int func_0B6020(int index);
extern int func_028960(void);
extern int func_0BCB20(void);
extern unsigned char func_027680(unsigned int index);
extern void func_0289D0(unsigned int value);
extern int func_028988(void);
extern int func_01A8A8(int a0, int a1);
extern void func_01A828(int state, int arg);
extern int func_0B96A8(void *o, int arg);
extern void func_0B2A20(void *cursor);

static __inline__ int Ready(void)
{
    return D_001FEFF8 >= 10;
}

void func_0C2C78(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001FF000) return;
    func_0C2398();
    s0 = (Sel *)func_0BA408(D_00329080);
    btn = func_088020(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B6020(0);
            func_028960();
            func_01A828(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B6020(0);
refuse:
            func_0B6020(7);
            if (!func_0BCB20()) {
                func_028960();
                func_01A828(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B6020(1);
            a = s0->wD0;
            if (a == D_0021A7F0) goto refuse;
            if (a == 6) {
                if (D_0021A7F0 == 0x17) goto refuse;
                if (func_027680(0x17)) func_0289D0(0x17);
                else func_0289D0(s0->wD0);
            } else {
                func_0289D0(a);
            }
            if (!func_028988()) func_01A8A8(D_001F3FCC, 1);
            else func_01A828(4, 0);
        }
    } else {
        func_0B96A8(D_00329080, btn);
    }
    func_0B2A20(D_001FCA30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001FEF84 = sel;
            if (D_001FEF68 != sel) {
                if (D_001FEF6C == 1) D_001FEF68 = sel;
                else D_001FEF6C = D_001FEF6C - 1;
            } else {
                if (D_001FEF6C < D_001FEF70) D_001FEF6C = D_001FEF6C + 1;
            }
        }
    }
}
