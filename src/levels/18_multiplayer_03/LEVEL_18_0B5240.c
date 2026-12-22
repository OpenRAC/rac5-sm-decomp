/* RAC5 role
 * Symbol: func_0B5240
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_10E728 reports
 *   saving is blocked and to state 0x1A when func_10E908 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_110A60 is the state setter of the menu machine; D_001B011C
 *   is the text shown by the prompt state and D_001B0124 is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B5240; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B5240 */
extern int D_001B0124;
extern unsigned char D_001B00A8;
extern int D_001B0094;
extern int D_001B010C;
extern int D_001B011C;
extern int D_001B0120;
extern int D_001B00D0[];

extern int func_10E728(int unused);
extern int func_10E908(int unused);
extern int func_10E980(void);
extern unsigned int func_10E928(int unused);
extern int func_10E9A0(void);
extern int func_10DFE0(int id);
extern void func_110A48(int *machine, int state);
extern void func_110A60(int *machine, int state);
extern unsigned int func_078F38(int mask);
extern int func_0A40A8(int index);
extern void func_0A0558(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001B0124;

    D_001B0094 = 0;
    if (state == 4) {
        D_001B011C = func_10DFE0(text);
        D_001B0120 = 0x1E;
        func_110A60(machine, 6);
    } else if (D_001B00A8) {
        func_110A60(machine, state);
    } else {
        func_110A48(machine, state);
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

void func_0B5240(int *machine)
{
    unsigned int buttons;

    if (func_10E728(1)) {
        func_110A48(machine, 0x1C);
    } else if (func_10E908(0) == 0) {
        func_110A60(machine, 0x1A);
    } else if (((int (*)(int unused))func_10E980)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10E928(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10E9A0()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_078F38(0x6B10);
        if (buttons & 8) {
            if (D_001B00A8) {
                D_001B010C = 0x1D;
                func_110A60(machine, 0x13);
            } else {
                func_110A60(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001B00A8) {
                D_001B010C = 0x1D;
                func_110A60(machine, 0x13);
            } else {
                func_110A60(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0A40A8(8);
            PreviousRow(&D_001B0094, 0, 3);
            func_0A0558(D_001B00D0);
        } else if (buttons & 0x40) {
            func_0A40A8(8);
            NextRow(&D_001B0094, 0, 3);
            func_0A0558(D_001B00D0);
        } else if (buttons & 0x4000) {
            if (D_001B00A8)
                func_110A60(machine, D_001B0124);
            else
                func_110A48(machine, D_001B0124);
        }
    }
}
