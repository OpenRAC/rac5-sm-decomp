/* RAC5 role
 * Symbol: func_09C660
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_093988 returns the selected list entry, func_08F6B0 plays a
 *   sound by index, func_022D18 stores the chosen number in D_001041D8 and
 *   func_0169D0 receives it. The purpose of func_09BD80 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09C660; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09C660 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_0010F758;
extern int D_0010F750;
extern int D_00131510;
extern int D_001041D8;
extern int D_0010F6C0;
extern int D_0010F6C4;
extern int D_0010F6C8;
extern int D_0010F6DC;
extern char D_0019A800[];
extern char D_0010D190[];
extern void func_09BD80(void);
extern int func_093988(void *list);
extern unsigned int func_067228(int value);
extern int func_08F6B0(int index);
extern int func_022CC8(void);
extern int func_0964D8(void);
extern unsigned char func_021CD8(unsigned int index);
extern void func_022D18(unsigned int value);
extern int func_022CF0(void);
extern int func_0169D0(int a0, int a1);
extern void func_016950(int state, int arg);
extern int func_092C28(void *o, int arg);
extern void func_08BA80(void *cursor);

static __inline__ int Ready(void)
{
    return D_0010F750 >= 10;
}

void func_09C660(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_0010F758) return;
    func_09BD80();
    s0 = (Sel *)func_093988(D_0019A800);
    btn = func_067228(1);
    if (btn & 8) {
        if (Ready()) {
            func_08F6B0(0);
            func_022CC8();
            func_016950(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_08F6B0(0);
refuse:
            func_08F6B0(7);
            if (!func_0964D8()) {
                func_022CC8();
                func_016950(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_08F6B0(1);
            a = s0->wD0;
            if (a == D_00131510) goto refuse;
            if (a == 6) {
                if (D_00131510 == 0x17) goto refuse;
                if (func_021CD8(0x17)) func_022D18(0x17);
                else func_022D18(s0->wD0);
            } else {
                func_022D18(a);
            }
            if (!func_022CF0()) func_0169D0(D_001041D8, 1);
            else func_016950(4, 0);
        }
    } else {
        func_092C28(D_0019A800, btn);
    }
    func_08BA80(D_0010D190);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_0010F6DC = sel;
            if (D_0010F6C0 != sel) {
                if (D_0010F6C4 == 1) D_0010F6C0 = sel;
                else D_0010F6C4 = D_0010F6C4 - 1;
            } else {
                if (D_0010F6C4 < D_0010F6C8) D_0010F6C4 = D_0010F6C4 + 1;
            }
        }
    }
}
