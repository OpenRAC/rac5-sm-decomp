/* RAC5 role
 * Symbol: func_0C9588
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0C0D18 returns the selected list entry, func_0BC930 plays a
 *   sound by index, func_029198 stores the chosen number in D_00208C4C and
 *   func_01B208 receives it. The purpose of func_0C8CA8 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C9588; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C9588 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00213FC0;
extern int D_00213FB8;
extern int D_0022F770;
extern int D_00208C4C;
extern int D_00213F28;
extern int D_00213F2C;
extern int D_00213F30;
extern int D_00213F44;
extern char D_00340580[];
extern char D_002119F0[];
extern void func_0C8CA8(void);
extern int func_0C0D18(void *list);
extern unsigned int func_08E950(int value);
extern int func_0BC930(int index);
extern int func_029148(void);
extern int func_0C3430(void);
extern unsigned char func_027E68(unsigned int index);
extern void func_029198(unsigned int value);
extern int func_029170(void);
extern int func_01B208(int a0, int a1);
extern void func_01B188(int state, int arg);
extern int func_0BFFB8(void *o, int arg);
extern void func_0B9330(void *cursor);

static __inline__ int Ready(void)
{
    return D_00213FB8 >= 10;
}

void func_0C9588(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00213FC0) return;
    func_0C8CA8();
    s0 = (Sel *)func_0C0D18(D_00340580);
    btn = func_08E950(1);
    if (btn & 8) {
        if (Ready()) {
            func_0BC930(0);
            func_029148();
            func_01B188(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0BC930(0);
refuse:
            func_0BC930(7);
            if (!func_0C3430()) {
                func_029148();
                func_01B188(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0BC930(1);
            a = s0->wD0;
            if (a == D_0022F770) goto refuse;
            if (a == 6) {
                if (D_0022F770 == 0x17) goto refuse;
                if (func_027E68(0x17)) func_029198(0x17);
                else func_029198(s0->wD0);
            } else {
                func_029198(a);
            }
            if (!func_029170()) func_01B208(D_00208C4C, 1);
            else func_01B188(4, 0);
        }
    } else {
        func_0BFFB8(D_00340580, btn);
    }
    func_0B9330(D_002119F0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00213F44 = sel;
            if (D_00213F28 != sel) {
                if (D_00213F2C == 1) D_00213F28 = sel;
                else D_00213F2C = D_00213F2C - 1;
            } else {
                if (D_00213F2C < D_00213F30) D_00213F2C = D_00213F2C + 1;
            }
        }
    }
}
