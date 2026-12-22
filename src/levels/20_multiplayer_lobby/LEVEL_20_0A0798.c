/* RAC5 role
 * Symbol: func_0A0798
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_0E2860 reports
 *   saving is blocked and to state 0x1A when func_0E2A40 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_0E4B98 is the state setter of the menu machine; D_0011137C
 *   is the text shown by the prompt state and D_00111384 is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A0798; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A0798 */
extern int D_00111384;
extern unsigned char D_00111308;
extern int D_001112F4;
extern int D_0011136C;
extern int D_0011137C;
extern int D_00111380;
extern int D_00111330[];

extern int func_0E2860(int unused);
extern int func_0E2A40(int unused);
extern int func_0E2AB8(void);
extern unsigned int func_0E2A60(int unused);
extern int func_0E2AD8(void);
extern int func_0E2118(int id);
extern void func_0E4B80(int *machine, int state);
extern void func_0E4B98(int *machine, int state);
extern unsigned int func_067228(int mask);
extern int func_08F6B0(int index);
extern void func_08BC40(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_00111384;

    D_001112F4 = 0;
    if (state == 4) {
        D_0011137C = func_0E2118(text);
        D_00111380 = 0x1E;
        func_0E4B98(machine, 6);
    } else if (D_00111308) {
        func_0E4B98(machine, state);
    } else {
        func_0E4B80(machine, state);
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

void func_0A0798(int *machine)
{
    unsigned int buttons;

    if (func_0E2860(1)) {
        func_0E4B80(machine, 0x1C);
    } else if (func_0E2A40(0) == 0) {
        func_0E4B98(machine, 0x1A);
    } else if (((int (*)(int unused))func_0E2AB8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_0E2A60(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_0E2AD8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_067228(0x6B10);
        if (buttons & 8) {
            if (D_00111308) {
                D_0011136C = 0x1D;
                func_0E4B98(machine, 0x13);
            } else {
                func_0E4B98(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00111308) {
                D_0011136C = 0x1D;
                func_0E4B98(machine, 0x13);
            } else {
                func_0E4B98(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_08F6B0(8);
            PreviousRow(&D_001112F4, 0, 3);
            func_08BC40(D_00111330);
        } else if (buttons & 0x40) {
            func_08F6B0(8);
            NextRow(&D_001112F4, 0, 3);
            func_08BC40(D_00111330);
        } else if (buttons & 0x4000) {
            if (D_00111308)
                func_0E4B98(machine, D_00111384);
            else
                func_0E4B80(machine, D_00111384);
        }
    }
}
