/* RAC5 role
 * Symbol: func_0B1A08
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0A8D30 returns the selected list entry, func_0A4928 plays a
 *   sound by index, func_025DA0 stores the chosen number in D_001A2C78 and
 *   func_018918 receives it. The purpose of func_0B1128 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B1A08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B1A08 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001AE1F8;
extern int D_001AE1F0;
extern int D_001D16A0;
extern int D_001A2C78;
extern int D_001AE160;
extern int D_001AE164;
extern int D_001AE168;
extern int D_001AE17C;
extern char D_00277140[];
extern char D_001ABC30[];
extern void func_0B1128(void);
extern int func_0A8D30(void *list);
extern unsigned int func_079AA0(int value);
extern int func_0A4928(int index);
extern int func_025D50(void);
extern int func_0AB880(void);
extern unsigned char func_024D08(unsigned int index);
extern void func_025DA0(unsigned int value);
extern int func_025D78(void);
extern int func_018918(int a0, int a1);
extern void func_018898(int state, int arg);
extern int func_0A7FD0(void *o, int arg);
extern void func_0A0C18(void *cursor);

static __inline__ int Ready(void)
{
    return D_001AE1F0 >= 10;
}

void func_0B1A08(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001AE1F8) return;
    func_0B1128();
    s0 = (Sel *)func_0A8D30(D_00277140);
    btn = func_079AA0(1);
    if (btn & 8) {
        if (Ready()) {
            func_0A4928(0);
            func_025D50();
            func_018898(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0A4928(0);
refuse:
            func_0A4928(7);
            if (!func_0AB880()) {
                func_025D50();
                func_018898(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0A4928(1);
            a = s0->wD0;
            if (a == D_001D16A0) goto refuse;
            if (a == 6) {
                if (D_001D16A0 == 0x17) goto refuse;
                if (func_024D08(0x17)) func_025DA0(0x17);
                else func_025DA0(s0->wD0);
            } else {
                func_025DA0(a);
            }
            if (!func_025D78()) func_018918(D_001A2C78, 1);
            else func_018898(4, 0);
        }
    } else {
        func_0A7FD0(D_00277140, btn);
    }
    func_0A0C18(D_001ABC30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001AE17C = sel;
            if (D_001AE160 != sel) {
                if (D_001AE164 == 1) D_001AE160 = sel;
                else D_001AE164 = D_001AE164 - 1;
            } else {
                if (D_001AE164 < D_001AE168) D_001AE164 = D_001AE164 + 1;
            }
        }
    }
}
