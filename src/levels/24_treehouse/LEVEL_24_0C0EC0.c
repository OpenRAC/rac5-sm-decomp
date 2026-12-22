/* RAC5 role
 * Symbol: func_0C0EC0
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_1286F8 reports
 *   saving is blocked and to state 0x1A when func_1288E0 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_12B1E0 is the state setter of the menu machine; D_001D18A4
 *   is the text shown by the prompt state and D_001D18AC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C0EC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C0EC0 */
extern int D_001D18AC;
extern unsigned char D_001D1830;
extern int D_001D181C;
extern int D_001D1894;
extern int D_001D18A4;
extern int D_001D18A8;
extern int D_001D1858[];

extern int func_1286F8(int unused);
extern int func_1288E0(int unused);
extern int func_1289D8(void);
extern unsigned int func_128900(void);
extern int func_1289F8(void);
extern int func_127FB0(int id);
extern void func_12B1C8(int *machine, int state);
extern void func_12B1E0(int *machine, int state);
extern unsigned int func_0812C0(int mask);
extern int func_0AF8B0(int index);
extern void func_0AC458(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001D18AC;

    D_001D181C = 0;
    if (state == 4) {
        D_001D18A4 = func_127FB0(text);
        D_001D18A8 = 0x1E;
        func_12B1E0(machine, 6);
    } else if (D_001D1830) {
        func_12B1E0(machine, state);
    } else {
        func_12B1C8(machine, state);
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

void func_0C0EC0(int *machine)
{
    unsigned int buttons;

    if (func_1286F8(1)) {
        func_12B1C8(machine, 0x1C);
    } else if (func_1288E0(0) == 0) {
        func_12B1E0(machine, 0x1A);
    } else if (((int (*)(int unused))func_1289D8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_128900)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_1289F8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_0812C0(0x6B10);
        if (buttons & 8) {
            if (D_001D1830) {
                D_001D1894 = 0x1D;
                func_12B1E0(machine, 0x13);
            } else {
                func_12B1E0(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001D1830) {
                D_001D1894 = 0x1D;
                func_12B1E0(machine, 0x13);
            } else {
                func_12B1E0(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0AF8B0(8);
            PreviousRow(&D_001D181C, 0, 3);
            func_0AC458(D_001D1858);
        } else if (buttons & 0x40) {
            func_0AF8B0(8);
            NextRow(&D_001D181C, 0, 3);
            func_0AC458(D_001D1858);
        } else if (buttons & 0x4000) {
            if (D_001D1830)
                func_12B1E0(machine, D_001D18AC);
            else
                func_12B1C8(machine, D_001D18AC);
        }
    }
}
