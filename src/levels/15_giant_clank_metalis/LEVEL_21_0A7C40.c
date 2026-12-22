/* RAC5 role
 * Symbol: func_0A7C40
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_0F1AC0 reports
 *   saving is blocked and to state 0x1A when func_0F1CA8 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_0F45A8 is the state setter of the menu machine; D_001558A4
 *   is the text shown by the prompt state and D_001558AC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A7C40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A7C40 */
extern int D_001558AC;
extern unsigned char D_00155830;
extern int D_0015581C;
extern int D_00155894;
extern int D_001558A4;
extern int D_001558A8;
extern int D_00155858[];

extern int func_0F1AC0(int unused);
extern int func_0F1CA8(int unused);
extern int func_0F1DA0(void);
extern unsigned int func_0F1CC8(void);
extern int func_0F1DC0(void);
extern int func_0F1378(int id);
extern void func_0F4590(int *machine, int state);
extern void func_0F45A8(int *machine, int state);
extern unsigned int func_06C700(int mask);
extern int func_096530(int index);
extern void func_0934A8(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001558AC;

    D_0015581C = 0;
    if (state == 4) {
        D_001558A4 = func_0F1378(text);
        D_001558A8 = 0x1E;
        func_0F45A8(machine, 6);
    } else if (D_00155830) {
        func_0F45A8(machine, state);
    } else {
        func_0F4590(machine, state);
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

void func_0A7C40(int *machine)
{
    unsigned int buttons;

    if (func_0F1AC0(1)) {
        func_0F4590(machine, 0x1C);
    } else if (func_0F1CA8(0) == 0) {
        func_0F45A8(machine, 0x1A);
    } else if (((int (*)(int unused))func_0F1DA0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_0F1CC8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_0F1DC0()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_06C700(0x6B10);
        if (buttons & 8) {
            if (D_00155830) {
                D_00155894 = 0x1D;
                func_0F45A8(machine, 0x13);
            } else {
                func_0F45A8(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00155830) {
                D_00155894 = 0x1D;
                func_0F45A8(machine, 0x13);
            } else {
                func_0F45A8(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_096530(8);
            PreviousRow(&D_0015581C, 0, 3);
            func_0934A8(D_00155858);
        } else if (buttons & 0x40) {
            func_096530(8);
            NextRow(&D_0015581C, 0, 3);
            func_0934A8(D_00155858);
        } else if (buttons & 0x4000) {
            if (D_00155830)
                func_0F45A8(machine, D_001558AC);
            else
                func_0F4590(machine, D_001558AC);
        }
    }
}
