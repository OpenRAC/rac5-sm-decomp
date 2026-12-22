/* RAC5 role
 * Symbol: func_0C3FC8
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0BB750 returns the selected list entry, func_0B71F8 plays a
 *   sound by index, func_028200 stores the chosen number in D_001FCFCC and
 *   func_019F28 receives it. The purpose of func_0C36E8 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C3FC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C3FC8 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_00208000;
extern int D_00207FF8;
extern int D_00223780;
extern int D_001FCFCC;
extern int D_00207F68;
extern int D_00207F6C;
extern int D_00207F70;
extern int D_00207F84;
extern char D_00332480[];
extern char D_00205A30[];
extern void func_0C36E8(void);
extern int func_0BB750(void *list);
extern unsigned int func_088388(int value);
extern int func_0B71F8(int index);
extern int func_0281B0(void);
extern int func_0BDE70(void);
extern unsigned char func_026F60(unsigned int index);
extern void func_028200(unsigned int value);
extern int func_0281D8(void);
extern int func_019F28(int a0, int a1);
extern void func_019EA8(int state, int arg);
extern int func_0BA9F0(void *o, int arg);
extern void func_0B3BF8(void *cursor);

static __inline__ int Ready(void)
{
    return D_00207FF8 >= 10;
}

void func_0C3FC8(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_00208000) return;
    func_0C36E8();
    s0 = (Sel *)func_0BB750(D_00332480);
    btn = func_088388(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B71F8(0);
            func_0281B0();
            func_019EA8(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B71F8(0);
refuse:
            func_0B71F8(7);
            if (!func_0BDE70()) {
                func_0281B0();
                func_019EA8(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B71F8(1);
            a = s0->wD0;
            if (a == D_00223780) goto refuse;
            if (a == 6) {
                if (D_00223780 == 0x17) goto refuse;
                if (func_026F60(0x17)) func_028200(0x17);
                else func_028200(s0->wD0);
            } else {
                func_028200(a);
            }
            if (!func_0281D8()) func_019F28(D_001FCFCC, 1);
            else func_019EA8(4, 0);
        }
    } else {
        func_0BA9F0(D_00332480, btn);
    }
    func_0B3BF8(D_00205A30);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_00207F84 = sel;
            if (D_00207F68 != sel) {
                if (D_00207F6C == 1) D_00207F68 = sel;
                else D_00207F6C = D_00207F6C - 1;
            } else {
                if (D_00207F6C < D_00207F70) D_00207F6C = D_00207F6C + 1;
            }
        }
    }
}
