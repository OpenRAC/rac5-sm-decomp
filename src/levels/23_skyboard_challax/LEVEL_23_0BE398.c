/* RAC5 role
 * Symbol: func_0BE398
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_124370 reports
 *   saving is blocked and to state 0x1A when func_124558 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_126E58 is the state setter of the menu machine; D_001D4024
 *   is the text shown by the prompt state and D_001D402C is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BE398; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BE398 */
extern int D_001D402C;
extern unsigned char D_001D3FB0;
extern int D_001D3F9C;
extern int D_001D4014;
extern int D_001D4024;
extern int D_001D4028;
extern int D_001D3FD8[];

extern int func_124370(int unused);
extern int func_124558(int unused);
extern int func_124650(void);
extern unsigned int func_124578(void);
extern int func_124670(void);
extern int func_123C28(int id);
extern void func_126E40(int *machine, int state);
extern void func_126E58(int *machine, int state);
extern unsigned int func_07DEE0(int mask);
extern int func_0ACDE8(int index);
extern void func_0A99C0(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001D402C;

    D_001D3F9C = 0;
    if (state == 4) {
        D_001D4024 = func_123C28(text);
        D_001D4028 = 0x1E;
        func_126E58(machine, 6);
    } else if (D_001D3FB0) {
        func_126E58(machine, state);
    } else {
        func_126E40(machine, state);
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

void func_0BE398(int *machine)
{
    unsigned int buttons;

    if (func_124370(1)) {
        func_126E40(machine, 0x1C);
    } else if (func_124558(0) == 0) {
        func_126E58(machine, 0x1A);
    } else if (((int (*)(int unused))func_124650)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_124578)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_124670()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_07DEE0(0x6B10);
        if (buttons & 8) {
            if (D_001D3FB0) {
                D_001D4014 = 0x1D;
                func_126E58(machine, 0x13);
            } else {
                func_126E58(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001D3FB0) {
                D_001D4014 = 0x1D;
                func_126E58(machine, 0x13);
            } else {
                func_126E58(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0ACDE8(8);
            PreviousRow(&D_001D3F9C, 0, 3);
            func_0A99C0(D_001D3FD8);
        } else if (buttons & 0x40) {
            func_0ACDE8(8);
            NextRow(&D_001D3F9C, 0, 3);
            func_0A99C0(D_001D3FD8);
        } else if (buttons & 0x4000) {
            if (D_001D3FB0)
                func_126E58(machine, D_001D402C);
            else
                func_126E40(machine, D_001D402C);
        }
    }
}
