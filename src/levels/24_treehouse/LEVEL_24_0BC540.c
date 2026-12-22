/* RAC5 role
 * Symbol: func_0BC540
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0B3C98 returns the selected list entry, func_0AF8B0 plays a
 *   sound by index, func_025F10 stores the chosen number in D_001C4C4C and
 *   func_018E98 receives it. The purpose of func_0BBC60 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BC540; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BC540 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001CFC80;
extern int D_001CFC78;
extern int D_001EB570;
extern int D_001C4C4C;
extern int D_001CFBE8;
extern int D_001CFBEC;
extern int D_001CFBF0;
extern int D_001CFC04;
extern char D_002F4F40[];
extern char D_001CD6B0[];
extern void func_0BBC60(void);
extern int func_0B3C98(void *list);
extern unsigned int func_0812C0(int value);
extern int func_0AF8B0(int index);
extern int func_025EC0(void);
extern int func_0B63E8(void);
extern unsigned char func_024FB0(unsigned int index);
extern void func_025F10(unsigned int value);
extern int func_025EE8(void);
extern int func_018E98(int a0, int a1);
extern void func_018E18(int state, int arg);
extern int func_0B2F38(void *o, int arg);
extern void func_0AC298(void *cursor);

static __inline__ int Ready(void)
{
    return D_001CFC78 >= 10;
}

void func_0BC540(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001CFC80) return;
    func_0BBC60();
    s0 = (Sel *)func_0B3C98(D_002F4F40);
    btn = func_0812C0(1);
    if (btn & 8) {
        if (Ready()) {
            func_0AF8B0(0);
            func_025EC0();
            func_018E18(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0AF8B0(0);
refuse:
            func_0AF8B0(7);
            if (!func_0B63E8()) {
                func_025EC0();
                func_018E18(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0AF8B0(1);
            a = s0->wD0;
            if (a == D_001EB570) goto refuse;
            if (a == 6) {
                if (D_001EB570 == 0x17) goto refuse;
                if (func_024FB0(0x17)) func_025F10(0x17);
                else func_025F10(s0->wD0);
            } else {
                func_025F10(a);
            }
            if (!func_025EE8()) func_018E98(D_001C4C4C, 1);
            else func_018E18(4, 0);
        }
    } else {
        func_0B2F38(D_002F4F40, btn);
    }
    func_0AC298(D_001CD6B0);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001CFC04 = sel;
            if (D_001CFBE8 != sel) {
                if (D_001CFBEC == 1) D_001CFBE8 = sel;
                else D_001CFBEC = D_001CFBEC - 1;
            } else {
                if (D_001CFBEC < D_001CFBF0) D_001CFBEC = D_001CFBEC + 1;
            }
        }
    }
}
