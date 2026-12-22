/* RAC5 role
 * Symbol: func_0B57A8
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_10EFF0 reports
 *   saving is blocked and to state 0x1A when func_10F1D0 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_111328 is the state setter of the menu machine; D_001A229C
 *   is the text shown by the prompt state and D_001A22A4 is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B57A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B57A8 */
extern int D_001A22A4;
extern unsigned char D_001A2228;
extern int D_001A2214;
extern int D_001A228C;
extern int D_001A229C;
extern int D_001A22A0;
extern int D_001A2250[];

extern int func_10EFF0(int unused);
extern int func_10F1D0(int unused);
extern int func_10F248(void);
extern unsigned int func_10F1F0(int unused);
extern int func_10F268(void);
extern int func_10E8A8(int id);
extern void func_111310(int *machine, int state);
extern void func_111328(int *machine, int state);
extern unsigned int func_07A030(int mask);
extern int func_0A4590(int index);
extern void func_0A0A40(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001A22A4;

    D_001A2214 = 0;
    if (state == 4) {
        D_001A229C = func_10E8A8(text);
        D_001A22A0 = 0x1E;
        func_111328(machine, 6);
    } else if (D_001A2228) {
        func_111328(machine, state);
    } else {
        func_111310(machine, state);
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

void func_0B57A8(int *machine)
{
    unsigned int buttons;

    if (func_10EFF0(1)) {
        func_111310(machine, 0x1C);
    } else if (func_10F1D0(0) == 0) {
        func_111328(machine, 0x1A);
    } else if (((int (*)(int unused))func_10F248)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10F1F0(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10F268()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_07A030(0x6B10);
        if (buttons & 8) {
            if (D_001A2228) {
                D_001A228C = 0x1D;
                func_111328(machine, 0x13);
            } else {
                func_111328(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001A2228) {
                D_001A228C = 0x1D;
                func_111328(machine, 0x13);
            } else {
                func_111328(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0A4590(8);
            PreviousRow(&D_001A2214, 0, 3);
            func_0A0A40(D_001A2250);
        } else if (buttons & 0x40) {
            func_0A4590(8);
            NextRow(&D_001A2214, 0, 3);
            func_0A0A40(D_001A2250);
        } else if (buttons & 0x4000) {
            if (D_001A2228)
                func_111328(machine, D_001A22A4);
            else
                func_111310(machine, D_001A22A4);
        }
    }
}
