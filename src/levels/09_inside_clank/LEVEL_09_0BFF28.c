/* RAC5 role
 * Symbol: func_0BFF28
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0B76B8 returns the selected list entry, func_0B32D0 plays a
 *   sound by index, func_027838 stores the chosen number in D_001DDDCC and
 *   func_019C98 receives it. The purpose of func_0BF648 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BFF28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BFF28 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001E8E00;
extern int D_001E8DF8;
extern int D_002043F0;
extern int D_001DDDCC;
extern int D_001E8D68;
extern int D_001E8D6C;
extern int D_001E8D70;
extern int D_001E8D84;
extern char D_00310800[];
extern char D_001E6830[];
extern void func_0BF648(void);
extern int func_0B76B8(void *list);
extern unsigned int func_0849D8(int value);
extern int func_0B32D0(int index);
extern int func_0277E8(void);
extern int func_0B9DD0(void);
extern unsigned char func_026688(unsigned int index);
extern void func_027838(unsigned int value);
extern int func_027810(void);
extern int func_019C98(int a0, int a1);
extern void func_019C18(int state, int arg);
extern int func_0B6958(void *o, int arg);
extern void func_0AFCD0(void *cursor);

static __inline__ int Ready(void)
{
    return D_001E8DF8 >= 10;
}

void func_0BFF28(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001E8E00) return;
    func_0BF648();
    s0 = (Sel *)func_0B76B8(D_00310800);
    btn = func_0849D8(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B32D0(0);
            func_0277E8();
            func_019C18(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B32D0(0);
refuse:
            func_0B32D0(7);
            if (!func_0B9DD0()) {
                func_0277E8();
                func_019C18(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B32D0(1);
            a = s0->wD0;
            if (a == D_002043F0) goto refuse;
            if (a == 6) {
                if (D_002043F0 == 0x17) goto refuse;
                if (func_026688(0x17)) func_027838(0x17);
                else func_027838(s0->wD0);
            } else {
                func_027838(a);
            }
            if (!func_027810()) func_019C98(D_001DDDCC, 1);
            else func_019C18(4, 0);
        }
    } else {
        func_0B6958(D_00310800, btn);
    }
    func_0AFCD0(D_001E6830);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001E8D84 = sel;
            if (D_001E8D68 != sel) {
                if (D_001E8D6C == 1) D_001E8D68 = sel;
                else D_001E8D6C = D_001E8D6C - 1;
            } else {
                if (D_001E8D6C < D_001E8D70) D_001E8D6C = D_001E8D6C + 1;
            }
        }
    }
}
