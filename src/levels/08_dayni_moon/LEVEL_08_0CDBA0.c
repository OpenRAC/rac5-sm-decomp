/* RAC5 role
 * Symbol: func_0CDBA0
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0C52F8 returns the selected list entry, func_0C0F10 plays a
 *   sound by index, func_028F48 stores the chosen number in D_0023CB4C and
 *   func_01B220 receives it. The purpose of func_0CD2C0 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CDBA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CDBA0 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00247EC0;
extern int D_00247EB8;
extern int D_00264470;
extern int D_0023CB4C;
extern int D_00247E28;
extern int D_00247E2C;
extern int D_00247E30;
extern int D_00247E44;
extern char D_00378300[];
extern char D_002458F0[];
extern void func_0CD2C0(void);
extern int func_0C52F8(void *list);
extern unsigned int func_090070(int value);
extern int func_0C0F10(int index);
extern int func_028ED8(void);
extern int func_0C7A48(void);
extern unsigned char func_027CA8(unsigned int index);
extern void func_028F48(unsigned int value);
extern int func_028F00(void);
extern int func_01B220(int a0, int a1);
extern void func_01B1A0(int state, int arg);
extern int func_0C4598(void *o, int arg);
extern void func_0BD6B8(void *cursor);

static __inline__ int Ready(void)
{
    return D_00247EB8 >= 10;
}

void func_0CDBA0(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00247EC0) return;
    func_0CD2C0();
    s0 = (Sel *)func_0C52F8(D_00378300);
    btn = func_090070(1);
    if (btn & 8) {
        if (Ready()) {
            func_0C0F10(0);
            func_028ED8();
            func_01B1A0(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0C0F10(0);
refuse:
            func_0C0F10(7);
            if (!func_0C7A48()) {
                func_028ED8();
                func_01B1A0(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0C0F10(1);
            a = s0->wD0;
            if (a == D_00264470) goto refuse;
            if (a == 6) {
                if (D_00264470 == 0x17) goto refuse;
                if (func_027CA8(0x17)) func_028F48(0x17);
                else func_028F48(s0->wD0);
            } else {
                func_028F48(a);
            }
            if (!func_028F00()) func_01B220(D_0023CB4C, 1);
            else func_01B1A0(4, 0);
        }
    } else {
        func_0C4598(D_00378300, btn);
    }
    func_0BD6B8(D_002458F0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00247E44 = sel;
            if (D_00247E28 != sel) {
                if (D_00247E2C == 1) D_00247E28 = sel;
                else D_00247E2C = D_00247E2C - 1;
            } else {
                if (D_00247E2C < D_00247E30) D_00247E2C = D_00247E2C + 1;
            }
        }
    }
}
