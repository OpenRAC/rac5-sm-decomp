/* RAC5 role
 * Symbol: func_0B5AA8
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_10A0C8 reports
 *   saving is blocked and to state 0x1A when func_10A2B0 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_10CBB0 is the state setter of the menu machine; D_0015FFA4
 *   is the text shown by the prompt state and D_0015FFAC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B5AA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B5AA8 */
extern int D_0015FFAC;
extern unsigned char D_0015FF30;
extern int D_0015FF1C;
extern int D_0015FF94;
extern int D_0015FFA4;
extern int D_0015FFA8;
extern int D_0015FF58[];

extern int func_10A0C8(int unused);
extern int func_10A2B0(int unused);
extern int func_10A3A8(void);
extern unsigned int func_10A2D0(void);
extern int func_10A3C8(void);
extern int func_109980(int id);
extern void func_10CB98(int *machine, int state);
extern void func_10CBB0(int *machine, int state);
extern unsigned int func_079438(int mask);
extern int func_0A4570(int index);
extern void func_0A1260(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_0015FFAC;

    D_0015FF1C = 0;
    if (state == 4) {
        D_0015FFA4 = func_109980(text);
        D_0015FFA8 = 0x1E;
        func_10CBB0(machine, 6);
    } else if (D_0015FF30) {
        func_10CBB0(machine, state);
    } else {
        func_10CB98(machine, state);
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

void func_0B5AA8(int *machine)
{
    unsigned int buttons;

    if (func_10A0C8(1)) {
        func_10CB98(machine, 0x1C);
    } else if (func_10A2B0(0) == 0) {
        func_10CBB0(machine, 0x1A);
    } else if (((int (*)(int unused))func_10A3A8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_10A2D0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10A3C8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_079438(0x6B10);
        if (buttons & 8) {
            if (D_0015FF30) {
                D_0015FF94 = 0x1D;
                func_10CBB0(machine, 0x13);
            } else {
                func_10CBB0(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_0015FF30) {
                D_0015FF94 = 0x1D;
                func_10CBB0(machine, 0x13);
            } else {
                func_10CBB0(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0A4570(8);
            PreviousRow(&D_0015FF1C, 0, 3);
            func_0A1260(D_0015FF58);
        } else if (buttons & 0x40) {
            func_0A4570(8);
            NextRow(&D_0015FF1C, 0, 3);
            func_0A1260(D_0015FF58);
        } else if (buttons & 0x4000) {
            if (D_0015FF30)
                func_10CBB0(machine, D_0015FFAC);
            else
                func_10CB98(machine, D_0015FFAC);
        }
    }
}
