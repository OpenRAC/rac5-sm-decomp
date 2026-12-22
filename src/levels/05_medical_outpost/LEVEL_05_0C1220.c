/* RAC5 role
 * Symbol: func_0C1220
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0B89B0 returns the selected list entry, func_0B45C8 plays a
 *   sound by index, func_027648 stores the chosen number in D_001E334C and
 *   func_019E40 receives it. The purpose of func_0C0940 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C1220; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C1220 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001EE380;
extern int D_001EE378;
extern int D_002096F0;
extern int D_001E334C;
extern int D_001EE2E8;
extern int D_001EE2EC;
extern int D_001EE2F0;
extern int D_001EE304;
extern char D_00314F40[];
extern char D_001EBDB0[];
extern void func_0C0940(void);
extern int func_0B89B0(void *list);
extern unsigned int func_085978(int value);
extern int func_0B45C8(int index);
extern int func_0275F8(void);
extern int func_0BB0C8(void);
extern unsigned char func_0263C0(unsigned int index);
extern void func_027648(unsigned int value);
extern int func_027620(void);
extern int func_019E40(int a0, int a1);
extern void func_019DC0(int state, int arg);
extern int func_0B7C50(void *o, int arg);
extern void func_0B0FE0(void *cursor);

static __inline__ int Ready(void)
{
    return D_001EE378 >= 10;
}

void func_0C1220(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001EE380) return;
    func_0C0940();
    s0 = (Sel *)func_0B89B0(D_00314F40);
    btn = func_085978(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B45C8(0);
            func_0275F8();
            func_019DC0(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B45C8(0);
refuse:
            func_0B45C8(7);
            if (!func_0BB0C8()) {
                func_0275F8();
                func_019DC0(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B45C8(1);
            a = s0->wD0;
            if (a == D_002096F0) goto refuse;
            if (a == 6) {
                if (D_002096F0 == 0x17) goto refuse;
                if (func_0263C0(0x17)) func_027648(0x17);
                else func_027648(s0->wD0);
            } else {
                func_027648(a);
            }
            if (!func_027620()) func_019E40(D_001E334C, 1);
            else func_019DC0(4, 0);
        }
    } else {
        func_0B7C50(D_00314F40, btn);
    }
    func_0B0FE0(D_001EBDB0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001EE304 = sel;
            if (D_001EE2E8 != sel) {
                if (D_001EE2EC == 1) D_001EE2E8 = sel;
                else D_001EE2EC = D_001EE2EC - 1;
            } else {
                if (D_001EE2EC < D_001EE2F0) D_001EE2EC = D_001EE2EC + 1;
            }
        }
    }
}
