/* RAC5 role
 * Symbol: func_0C73E0
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_130FC0 reports
 *   saving is blocked and to state 0x1A when func_1311A8 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_133AA8 is the state setter of the menu machine; D_002192A4
 *   is the text shown by the prompt state and D_002192AC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C73E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C73E0 */
extern int D_002192AC;
extern unsigned char D_00219230;
extern int D_0021921C;
extern int D_00219294;
extern int D_002192A4;
extern int D_002192A8;
extern int D_00219258[];

extern int func_130FC0(int unused);
extern int func_1311A8(int unused);
extern int func_1312A0(void);
extern unsigned int func_1311C8(void);
extern int func_1312C0(void);
extern int func_130878(int id);
extern void func_133A90(int *machine, int state);
extern void func_133AA8(int *machine, int state);
extern unsigned int func_087E78(int mask);
extern int func_0B5E08(int index);
extern void func_0B29C8(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_002192AC;

    D_0021921C = 0;
    if (state == 4) {
        D_002192A4 = func_130878(text);
        D_002192A8 = 0x1E;
        func_133AA8(machine, 6);
    } else if (D_00219230) {
        func_133AA8(machine, state);
    } else {
        func_133A90(machine, state);
    }
}

static __inline__ void PreviousRow(int *row, int first, int last)
{
    (*row)--;
    if (*row < first)
        *row = last;
}

static __inline__ void NextRow(int *row, int first, int last)
{
    (*row)++;
    if (*row > last)
        *row = first;
}

void func_0C73E0(int *machine)
{
    unsigned int buttons;

    if (func_130FC0(1)) {
        func_133A90(machine, 0x1C);
    } else if (func_1311A8(0) == 0) {
        func_133AA8(machine, 0x1A);
    } else if (((int (*)(int unused))func_1312A0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_1311C8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_1312C0()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_087E78(0x6B10);
        if (buttons & 8) {
            if (D_00219230) {
                D_00219294 = 0x1D;
                func_133AA8(machine, 0x13);
            } else {
                func_133AA8(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00219230) {
                D_00219294 = 0x1D;
                func_133AA8(machine, 0x13);
            } else {
                func_133AA8(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B5E08(8);
            PreviousRow(&D_0021921C, 0, 3);
            func_0B29C8(D_00219258);
        } else if (buttons & 0x40) {
            func_0B5E08(8);
            NextRow(&D_0021921C, 0, 3);
            func_0B29C8(D_00219258);
        } else if (buttons & 0x4000) {
            if (D_00219230)
                func_133AA8(machine, D_002192AC);
            else
                func_133A90(machine, D_002192AC);
        }
    }
}
