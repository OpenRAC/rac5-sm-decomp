/* RAC5 role
 * Symbol: func_0B1128
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0A88B0 returns the selected list entry, func_0A4570 plays a
 *   sound by index, func_022F68 stores the chosen number in D_0015334C and
 *   func_016EC0 receives it. The purpose of func_0B0848 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B1128; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B1128 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_0015E380;
extern int D_0015E378;
extern int D_00177C70;
extern int D_0015334C;
extern int D_0015E2E8;
extern int D_0015E2EC;
extern int D_0015E2F0;
extern int D_0015E304;
extern char D_0027EC40[];
extern char D_0015BDB0[];
extern void func_0B0848(void);
extern int func_0A88B0(void *list);
extern unsigned int func_079438(int value);
extern int func_0A4570(int index);
extern int func_022F18(void);
extern int func_0AAFD0(void);
extern unsigned char func_022010(unsigned int index);
extern void func_022F68(unsigned int value);
extern int func_022F40(void);
extern int func_016EC0(int a0, int a1);
extern void func_016E40(int state, int arg);
extern int func_0A7B50(void *o, int arg);
extern void func_0A10A0(void *cursor);

static __inline__ int Ready(void)
{
    return D_0015E378 >= 10;
}

void func_0B1128(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_0015E380) return;
    func_0B0848();
    s0 = (Sel *)func_0A88B0(D_0027EC40);
    btn = func_079438(1);
    if (btn & 8) {
        if (Ready()) {
            func_0A4570(0);
            func_022F18();
            func_016E40(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0A4570(0);
refuse:
            func_0A4570(7);
            if (!func_0AAFD0()) {
                func_022F18();
                func_016E40(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0A4570(1);
            a = s0->wD0;
            if (a == D_00177C70) goto refuse;
            if (a == 6) {
                if (D_00177C70 == 0x17) goto refuse;
                if (func_022010(0x17)) func_022F68(0x17);
                else func_022F68(s0->wD0);
            } else {
                func_022F68(a);
            }
            if (!func_022F40()) func_016EC0(D_0015334C, 1);
            else func_016E40(4, 0);
        }
    } else {
        func_0A7B50(D_0027EC40, btn);
    }
    func_0A10A0(D_0015BDB0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_0015E304 = sel;
            if (D_0015E2E8 != sel) {
                if (D_0015E2EC == 1) D_0015E2E8 = sel;
                else D_0015E2EC = D_0015E2EC - 1;
            } else {
                if (D_0015E2EC < D_0015E2F0) D_0015E2EC = D_0015E2EC + 1;
            }
        }
    }
}
