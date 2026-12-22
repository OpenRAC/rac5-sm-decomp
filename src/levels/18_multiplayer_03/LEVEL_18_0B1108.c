/* RAC5 role
 * Symbol: func_0B1108
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0A8430 returns the selected list entry, func_0A40A8 plays a
 *   sound by index, func_0257A8 stores the chosen number in D_001A2F78 and
 *   func_018260 receives it. The purpose of func_0B0828 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B1108; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B1108 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001AE4F8;
extern int D_001AE4F0;
extern int D_001D1A20;
extern int D_001A2F78;
extern int D_001AE460;
extern int D_001AE464;
extern int D_001AE468;
extern int D_001AE47C;
extern char D_00277340[];
extern char D_001ABF30[];
extern void func_0B0828(void);
extern int func_0A8430(void *list);
extern unsigned int func_078F38(int value);
extern int func_0A40A8(int index);
extern int func_025758(void);
extern int func_0AAF80(void);
extern unsigned char func_024710(unsigned int index);
extern void func_0257A8(unsigned int value);
extern int func_025780(void);
extern int func_018260(int a0, int a1);
extern void func_0181E0(int state, int arg);
extern int func_0A76D0(void *o, int arg);
extern void func_0A0398(void *cursor);

static __inline__ int Ready(void)
{
    return D_001AE4F0 >= 10;
}

void func_0B1108(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001AE4F8) return;
    func_0B0828();
    s0 = (Sel *)func_0A8430(D_00277340);
    btn = func_078F38(1);
    if (btn & 8) {
        if (Ready()) {
            func_0A40A8(0);
            func_025758();
            func_0181E0(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0A40A8(0);
refuse:
            func_0A40A8(7);
            if (!func_0AAF80()) {
                func_025758();
                func_0181E0(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0A40A8(1);
            a = s0->wD0;
            if (a == D_001D1A20) goto refuse;
            if (a == 6) {
                if (D_001D1A20 == 0x17) goto refuse;
                if (func_024710(0x17)) func_0257A8(0x17);
                else func_0257A8(s0->wD0);
            } else {
                func_0257A8(a);
            }
            if (!func_025780()) func_018260(D_001A2F78, 1);
            else func_0181E0(4, 0);
        }
    } else {
        func_0A76D0(D_00277340, btn);
    }
    func_0A0398(D_001ABF30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001AE47C = sel;
            if (D_001AE460 != sel) {
                if (D_001AE464 == 1) D_001AE460 = sel;
                else D_001AE464 = D_001AE464 - 1;
            } else {
                if (D_001AE464 < D_001AE468) D_001AE464 = D_001AE464 + 1;
            }
        }
    }
}
