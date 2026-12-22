/* RAC5 role
 * Symbol: func_0C48A8
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_12BB90 reports
 *   saving is blocked and to state 0x1A when func_12BD78 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_12E678 is the state setter of the menu machine; D_001EAA24
 *   is the text shown by the prompt state and D_001EAA2C is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C48A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C48A8 */
extern int D_001EAA2C;
extern unsigned char D_001EA9B0;
extern int D_001EA99C;
extern int D_001EAA14;
extern int D_001EAA24;
extern int D_001EAA28;
extern int D_001EA9D8[];

extern int func_12BB90(int unused);
extern int func_12BD78(int unused);
extern int func_12BE70(void);
extern unsigned int func_12BD98(void);
extern int func_12BE90(void);
extern int func_12B448(int id);
extern void func_12E660(int *machine, int state);
extern void func_12E678(int *machine, int state);
extern unsigned int func_0849D8(int mask);
extern int func_0B32D0(int index);
extern void func_0AFE90(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001EAA2C;

    D_001EA99C = 0;
    if (state == 4) {
        D_001EAA24 = func_12B448(text);
        D_001EAA28 = 0x1E;
        func_12E678(machine, 6);
    } else if (D_001EA9B0) {
        func_12E678(machine, state);
    } else {
        func_12E660(machine, state);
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

void func_0C48A8(int *machine)
{
    unsigned int buttons;

    if (func_12BB90(1)) {
        func_12E660(machine, 0x1C);
    } else if (func_12BD78(0) == 0) {
        func_12E678(machine, 0x1A);
    } else if (((int (*)(int unused))func_12BE70)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_12BD98)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_12BE90()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_0849D8(0x6B10);
        if (buttons & 8) {
            if (D_001EA9B0) {
                D_001EAA14 = 0x1D;
                func_12E678(machine, 0x13);
            } else {
                func_12E678(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001EA9B0) {
                D_001EAA14 = 0x1D;
                func_12E678(machine, 0x13);
            } else {
                func_12E678(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B32D0(8);
            PreviousRow(&D_001EA99C, 0, 3);
            func_0AFE90(D_001EA9D8);
        } else if (buttons & 0x40) {
            func_0B32D0(8);
            NextRow(&D_001EA99C, 0, 3);
            func_0AFE90(D_001EA9D8);
        } else if (buttons & 0x4000) {
            if (D_001EA9B0)
                func_12E678(machine, D_001EAA2C);
            else
                func_12E660(machine, D_001EAA2C);
        }
    }
}
