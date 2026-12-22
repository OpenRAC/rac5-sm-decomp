/* RAC5 role
 * Symbol: func_0C8A38
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_130A58 reports
 *   saving is blocked and to state 0x1A when func_130C40 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_133560 is the state setter of the menu machine; D_00209C24
 *   is the text shown by the prompt state and D_00209C2C is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C8A38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C8A38 */
extern int D_00209C2C;
extern unsigned char D_00209BB0;
extern int D_00209B9C;
extern int D_00209C14;
extern int D_00209C24;
extern int D_00209C28;
extern int D_00209BD8[];

extern int func_130A58(int unused);
extern int func_130C40(int unused);
extern int func_130D38(void);
extern unsigned int func_130C60(void);
extern int func_130D58(void);
extern int func_130310(int id);
extern void func_133548(int *machine, int state);
extern void func_133560(int *machine, int state);
extern unsigned int func_088388(int mask);
extern int func_0B71F8(int index);
extern void func_0B3DB8(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_00209C2C;

    D_00209B9C = 0;
    if (state == 4) {
        D_00209C24 = func_130310(text);
        D_00209C28 = 0x1E;
        func_133560(machine, 6);
    } else if (D_00209BB0) {
        func_133560(machine, state);
    } else {
        func_133548(machine, state);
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

void func_0C8A38(int *machine)
{
    unsigned int buttons;

    if (func_130A58(1)) {
        func_133548(machine, 0x1C);
    } else if (func_130C40(0) == 0) {
        func_133560(machine, 0x1A);
    } else if (((int (*)(int unused))func_130D38)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_130C60)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_130D58()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_088388(0x6B10);
        if (buttons & 8) {
            if (D_00209BB0) {
                D_00209C14 = 0x1D;
                func_133560(machine, 0x13);
            } else {
                func_133560(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00209BB0) {
                D_00209C14 = 0x1D;
                func_133560(machine, 0x13);
            } else {
                func_133560(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B71F8(8);
            PreviousRow(&D_00209B9C, 0, 3);
            func_0B3DB8(D_00209BD8);
        } else if (buttons & 0x40) {
            func_0B71F8(8);
            NextRow(&D_00209B9C, 0, 3);
            func_0B3DB8(D_00209BD8);
        } else if (buttons & 0x4000) {
            if (D_00209BB0)
                func_133560(machine, D_00209C2C);
            else
                func_133548(machine, D_00209C2C);
        }
    }
}
