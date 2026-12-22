/* RAC5 role
 * Symbol: func_0CDF08
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_138FA8 reports
 *   saving is blocked and to state 0x1A when func_139190 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_13BA90 is the state setter of the menu machine; D_00215BE4
 *   is the text shown by the prompt state and D_00215BEC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CDF08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CDF08 */
extern int D_00215BEC;
extern unsigned char D_00215B70;
extern int D_00215B5C;
extern int D_00215BD4;
extern int D_00215BE4;
extern int D_00215BE8;
extern int D_00215B98[];

extern int func_138FA8(int unused);
extern int func_139190(int unused);
extern int func_139288(void);
extern unsigned int func_1391B0(void);
extern int func_1392A8(void);
extern int func_138860(int id);
extern void func_13BA78(int *machine, int state);
extern void func_13BA90(int *machine, int state);
extern unsigned int func_08E950(int mask);
extern int func_0BC930(int index);
extern void func_0B94F0(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_00215BEC;

    D_00215B5C = 0;
    if (state == 4) {
        D_00215BE4 = func_138860(text);
        D_00215BE8 = 0x1E;
        func_13BA90(machine, 6);
    } else if (D_00215B70) {
        func_13BA90(machine, state);
    } else {
        func_13BA78(machine, state);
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

void func_0CDF08(int *machine)
{
    unsigned int buttons;

    if (func_138FA8(1)) {
        func_13BA78(machine, 0x1C);
    } else if (func_139190(0) == 0) {
        func_13BA90(machine, 0x1A);
    } else if (((int (*)(int unused))func_139288)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_1391B0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_1392A8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_08E950(0x6B10);
        if (buttons & 8) {
            if (D_00215B70) {
                D_00215BD4 = 0x1D;
                func_13BA90(machine, 0x13);
            } else {
                func_13BA90(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00215B70) {
                D_00215BD4 = 0x1D;
                func_13BA90(machine, 0x13);
            } else {
                func_13BA90(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0BC930(8);
            PreviousRow(&D_00215B5C, 0, 3);
            func_0B94F0(D_00215B98);
        } else if (buttons & 0x40) {
            func_0BC930(8);
            NextRow(&D_00215B5C, 0, 3);
            func_0B94F0(D_00215B98);
        } else if (buttons & 0x4000) {
            if (D_00215B70)
                func_13BA90(machine, D_00215BEC);
            else
                func_13BA78(machine, D_00215BEC);
        }
    }
}
