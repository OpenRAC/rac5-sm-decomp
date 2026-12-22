/* RAC5 role
 * Symbol: func_0BD578
 * Name: UpdateLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: medium
 * Behavior: Runs one frame of a selection menu unless a global byte disables
 *   it. It draws or prepares the menu, reads the pad, then either closes the
 *   menu, refuses with a sound, confirms the selected level or passes the
 *   buttons to the list handler. Finally it advances the pulse object and
 *   moves a counter and the shown index toward the current selection.
 * Evidence: func_0B4D08 returns the selected list entry, func_0B0848 plays a
 *   sound by index, func_026DB8 stores the chosen number in D_001E2ECC and
 *   func_0190A8 receives it. The purpose of func_0BCC98 and the meaning of the
 *   numbers 6 and 0x17 are not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BD578; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BD578 */
typedef struct { char pad0[0xD0]; int wD0; } Sel;
extern unsigned char D_001EDF00;
extern int D_001EDEF8;
extern int D_00209670;
extern int D_001E2ECC;
extern int D_001EDE68;
extern int D_001EDE6C;
extern int D_001EDE70;
extern int D_001EDE84;
extern char D_00315E00[];
extern char D_001EB930[];
extern void func_0BCC98(void);
extern int func_0B4D08(void *list);
extern unsigned int func_080E98(int value);
extern int func_0B0848(int index);
extern int func_026D68(void);
extern int func_0B7420(void);
extern unsigned char func_025B30(unsigned int index);
extern void func_026DB8(unsigned int value);
extern int func_026D90(void);
extern int func_0190A8(int a0, int a1);
extern void func_019028(int state, int arg);
extern int func_0B3FA8(void *o, int arg);
extern void func_0AD260(void *cursor);

static __inline__ int Ready(void)
{
    return D_001EDEF8 >= 10;
}

void func_0BD578(void)
{
    Sel *s0;
    int btn;
    int a;
    int sel;

    if (D_001EDF00) return;
    func_0BCC98();
    s0 = (Sel *)func_0B4D08(D_00315E00);
    btn = func_080E98(1);
    if (btn & 8) {
        if (Ready()) {
            func_0B0848(0);
            func_026D68();
            func_019028(4, 0);
        }
    } else if (btn & 0x1000) {
        if (Ready()) {
            func_0B0848(0);
refuse:
            func_0B0848(7);
            if (!func_0B7420()) {
                func_026D68();
                func_019028(4, 0);
            }
        }
    } else if (btn & 0x4000) {
        if (s0) {
            func_0B0848(1);
            a = s0->wD0;
            if (a == D_00209670) goto refuse;
            if (a == 6) {
                if (D_00209670 == 0x17) goto refuse;
                if (func_025B30(0x17)) func_026DB8(0x17);
                else func_026DB8(s0->wD0);
            } else {
                func_026DB8(a);
            }
            if (!func_026D90()) func_0190A8(D_001E2ECC, 1);
            else func_019028(4, 0);
        }
    } else {
        func_0B3FA8(D_00315E00, btn);
    }
    func_0AD260(D_001EB930);
    if (s0) {
        if (s0->wD0) {
            sel = s0->wD0 - 1;
            D_001EDE84 = sel;
            if (D_001EDE68 != sel) {
                if (D_001EDE6C == 1) D_001EDE68 = sel;
                else D_001EDE6C = D_001EDE6C - 1;
            } else {
                if (D_001EDE6C < D_001EDE70) D_001EDE6C = D_001EDE6C + 1;
            }
        }
    }
}
