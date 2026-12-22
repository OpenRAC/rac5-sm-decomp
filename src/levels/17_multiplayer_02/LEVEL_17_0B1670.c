/* RAC5 role
 * Symbol: func_0B1670
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0A8998 returns the selected list entry, func_0A4590 plays a
 *   sound by index, func_025B78 stores the chosen number in D_001950F8 and
 *   func_018598 receives it. The purpose of func_0B0D90 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B1670; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B1670 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001A0678;
extern int D_001A0670;
extern int D_001C3920;
extern int D_001950F8;
extern int D_001A05E0;
extern int D_001A05E4;
extern int D_001A05E8;
extern int D_001A05FC;
extern char D_002682C0[];
extern char D_0019E0B0[];
extern void func_0B0D90(void);
extern int func_0A8998(void *list);
extern unsigned int func_07A030(int value);
extern int func_0A4590(int index);
extern int func_025B28(void);
extern int func_0AB4E8(void);
extern unsigned char func_024AE0(unsigned int index);
extern void func_025B78(unsigned int value);
extern int func_025B50(void);
extern int func_018598(int a0, int a1);
extern void func_018518(int state, int arg);
extern int func_0A7C38(void *o, int arg);
extern void func_0A0880(void *cursor);

static __inline__ int Ready(void)
{
    return D_001A0670 >= 10;
}

void func_0B1670(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001A0678) return;
    func_0B0D90();
    s0 = (Sel *)func_0A8998(D_002682C0);
    btn = func_07A030(1);
    if (btn & 8) {
        if (Ready()) {
            func_0A4590(0);
            func_025B28();
            func_018518(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0A4590(0);
refuse:
            func_0A4590(7);
            if (!func_0AB4E8()) {
                func_025B28();
                func_018518(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0A4590(1);
            a = s0->wD0;
            if (a == D_001C3920) goto refuse;
            if (a == 6) {
                if (D_001C3920 == 0x17) goto refuse;
                if (func_024AE0(0x17)) func_025B78(0x17);
                else func_025B78(s0->wD0);
            } else {
                func_025B78(a);
            }
            if (!func_025B50()) func_018598(D_001950F8, 1);
            else func_018518(4, 0);
        }
    } else {
        func_0A7C38(D_002682C0, btn);
    }
    func_0A0880(D_0019E0B0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001A05FC = sel;
            if (D_001A05E0 != sel) {
                if (D_001A05E4 == 1) D_001A05E0 = sel;
                else D_001A05E4 = D_001A05E4 - 1;
            } else {
                if (D_001A05E4 < D_001A05E8) D_001A05E4 = D_001A05E4 + 1;
            }
        }
    }
}
