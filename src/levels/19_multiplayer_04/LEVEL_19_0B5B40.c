/* RAC5 role
 * Symbol: func_0B5B40
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_110118 reports
 *   saving is blocked and to state 0x1A when func_1102F8 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_112450 is the state setter of the menu machine; D_001AFE1C
 *   is the text shown by the prompt state and D_001AFE24 is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B5B40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B5B40 */
extern int D_001AFE24;
extern unsigned char D_001AFDA8;
extern int D_001AFD94;
extern int D_001AFE0C;
extern int D_001AFE1C;
extern int D_001AFE20;
extern int D_001AFDD0[];

extern int func_110118(int unused);
extern int func_1102F8(int unused);
extern int func_110370(void);
extern unsigned int func_110318(int unused);
extern int func_110390(void);
extern int func_10F9D0(int id);
extern void func_112438(int *machine, int state);
extern void func_112450(int *machine, int state);
extern unsigned int func_079AA0(int mask);
extern int func_0A4928(int index);
extern void func_0A0DD8(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001AFE24;

    D_001AFD94 = 0;
    if (state == 4) {
        D_001AFE1C = func_10F9D0(text);
        D_001AFE20 = 0x1E;
        func_112450(machine, 6);
    } else if (D_001AFDA8) {
        func_112450(machine, state);
    } else {
        func_112438(machine, state);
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

void func_0B5B40(int *machine)
{
    unsigned int buttons;

    if (func_110118(1)) {
        func_112438(machine, 0x1C);
    } else if (func_1102F8(0) == 0) {
        func_112450(machine, 0x1A);
    } else if (((int (*)(int unused))func_110370)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_110318(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_110390()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_079AA0(0x6B10);
        if (buttons & 8) {
            if (D_001AFDA8) {
                D_001AFE0C = 0x1D;
                func_112450(machine, 0x13);
            } else {
                func_112450(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001AFDA8) {
                D_001AFE0C = 0x1D;
                func_112450(machine, 0x13);
            } else {
                func_112450(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0A4928(8);
            PreviousRow(&D_001AFD94, 0, 3);
            func_0A0DD8(D_001AFDD0);
        } else if (buttons & 0x40) {
            func_0A4928(8);
            NextRow(&D_001AFD94, 0, 3);
            func_0A0DD8(D_001AFDD0);
        } else if (buttons & 0x4000) {
            if (D_001AFDA8)
                func_112450(machine, D_001AFE24);
            else
                func_112438(machine, D_001AFE24);
        }
    }
}
