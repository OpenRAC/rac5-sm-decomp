/* RAC5 role
 * Symbol: func_0CCE10
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_13F078 reports
 *   saving is blocked and to state 0x1A when func_13F260 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_141B60 is the state setter of the menu machine; D_0021A0E4
 *   is the text shown by the prompt state and D_0021A0EC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CCE10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CCE10 */
extern int D_0021A0EC;
extern unsigned char D_0021A070;
extern int D_0021A05C;
extern int D_0021A0D4;
extern int D_0021A0E4;
extern int D_0021A0E8;
extern int D_0021A098[];

extern int func_13F078(int unused);
extern int func_13F260(int unused);
extern int func_13F358(void);
extern unsigned int func_13F280(void);
extern int func_13F378(void);
extern int func_13E930(int id);
extern void func_141B48(int *machine, int state);
extern void func_141B60(int *machine, int state);
extern unsigned int func_08B2B8(int mask);
extern int func_0BB828(int index);
extern void func_0B8190(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_0021A0EC;

    D_0021A05C = 0;
    if (state == 4) {
        D_0021A0E4 = func_13E930(text);
        D_0021A0E8 = 0x1E;
        func_141B60(machine, 6);
    } else if (D_0021A070) {
        func_141B60(machine, state);
    } else {
        func_141B48(machine, state);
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

void func_0CCE10(int *machine)
{
    unsigned int buttons;

    if (func_13F078(1)) {
        func_141B48(machine, 0x1C);
    } else if (func_13F260(0) == 0) {
        func_141B60(machine, 0x1A);
    } else if (((int (*)(int unused))func_13F358)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_13F280)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_13F378()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_08B2B8(0x6B10);
        if (buttons & 8) {
            if (D_0021A070) {
                D_0021A0D4 = 0x1D;
                func_141B60(machine, 0x13);
            } else {
                func_141B60(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_0021A070) {
                D_0021A0D4 = 0x1D;
                func_141B60(machine, 0x13);
            } else {
                func_141B60(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0BB828(8);
            PreviousRow(&D_0021A05C, 0, 3);
            func_0B8190(D_0021A098);
        } else if (buttons & 0x40) {
            func_0BB828(8);
            NextRow(&D_0021A05C, 0, 3);
            func_0B8190(D_0021A098);
        } else if (buttons & 0x4000) {
            if (D_0021A070)
                func_141B60(machine, D_0021A0EC);
            else
                func_141B48(machine, D_0021A0EC);
        }
    }
}
