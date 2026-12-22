/* RAC5 role
 * Symbol: func_0B6268
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_10FA78 reports
 *   saving is blocked and to state 0x1A when func_10FC58 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_111DB0 is the state setter of the menu machine; D_001AEC9C
 *   is the text shown by the prompt state and D_001AECA4 is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B6268; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B6268 */
extern int D_001AECA4;
extern unsigned char D_001AEC28;
extern int D_001AEC14;
extern int D_001AEC8C;
extern int D_001AEC9C;
extern int D_001AECA0;
extern int D_001AEC50[];

extern int func_10FA78(int unused);
extern int func_10FC58(int unused);
extern int func_10FCD0(void);
extern unsigned int func_10FC78(int unused);
extern int func_10FCF0(void);
extern int func_10F330(int id);
extern void func_111D98(int *machine, int state);
extern void func_111DB0(int *machine, int state);
extern unsigned int func_0795B8(int mask);
extern int func_0A50B0(int index);
extern void func_0A1548(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001AECA4;

    D_001AEC14 = 0;
    if (state == 4) {
        D_001AEC9C = func_10F330(text);
        D_001AECA0 = 0x1E;
        func_111DB0(machine, 6);
    } else if (D_001AEC28) {
        func_111DB0(machine, state);
    } else {
        func_111D98(machine, state);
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

void func_0B6268(int *machine)
{
    unsigned int buttons;

    if (func_10FA78(1)) {
        func_111D98(machine, 0x1C);
    } else if (func_10FC58(0) == 0) {
        func_111DB0(machine, 0x1A);
    } else if (((int (*)(int unused))func_10FCD0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10FC78(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_10FCF0()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_0795B8(0x6B10);
        if (buttons & 8) {
            if (D_001AEC28) {
                D_001AEC8C = 0x1D;
                func_111DB0(machine, 0x13);
            } else {
                func_111DB0(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001AEC28) {
                D_001AEC8C = 0x1D;
                func_111DB0(machine, 0x13);
            } else {
                func_111DB0(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0A50B0(8);
            PreviousRow(&D_001AEC14, 0, 3);
            func_0A1548(D_001AEC50);
        } else if (buttons & 0x40) {
            func_0A50B0(8);
            NextRow(&D_001AEC14, 0, 3);
            func_0A1548(D_001AEC50);
        } else if (buttons & 0x4000) {
            if (D_001AEC28)
                func_111DB0(machine, D_001AECA4);
            else
                func_111D98(machine, D_001AECA4);
        }
    }
}
