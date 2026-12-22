/* RAC5 role
 * Symbol: func_0D2520
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_144130 reports
 *   saving is blocked and to state 0x1A when func_144318 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_146C18 is the state setter of the menu machine; D_00249AE4
 *   is the text shown by the prompt state and D_00249AEC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D2520; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D2520 */
extern int D_00249AEC;
extern unsigned char D_00249A70;
extern int D_00249A5C;
extern int D_00249AD4;
extern int D_00249AE4;
extern int D_00249AE8;
extern int D_00249A98[];

extern int func_144130(int unused);
extern int func_144318(int unused);
extern int func_144410(void);
extern unsigned int func_144338(void);
extern int func_144430(void);
extern int func_1439E8(int id);
extern void func_146C00(int *machine, int state);
extern void func_146C18(int *machine, int state);
extern unsigned int func_090070(int mask);
extern int func_0C0F10(int index);
extern void func_0BD878(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_00249AEC;

    D_00249A5C = 0;
    if (state == 4) {
        D_00249AE4 = func_1439E8(text);
        D_00249AE8 = 0x1E;
        func_146C18(machine, 6);
    } else if (D_00249A70) {
        func_146C18(machine, state);
    } else {
        func_146C00(machine, state);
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

void func_0D2520(int *machine)
{
    unsigned int buttons;

    if (func_144130(1)) {
        func_146C00(machine, 0x1C);
    } else if (func_144318(0) == 0) {
        func_146C18(machine, 0x1A);
    } else if (((int (*)(int unused))func_144410)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_144338)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_144430()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_090070(0x6B10);
        if (buttons & 8) {
            if (D_00249A70) {
                D_00249AD4 = 0x1D;
                func_146C18(machine, 0x13);
            } else {
                func_146C18(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00249A70) {
                D_00249AD4 = 0x1D;
                func_146C18(machine, 0x13);
            } else {
                func_146C18(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0C0F10(8);
            PreviousRow(&D_00249A5C, 0, 3);
            func_0BD878(D_00249A98);
        } else if (buttons & 0x40) {
            func_0C0F10(8);
            NextRow(&D_00249A5C, 0, 3);
            func_0BD878(D_00249A98);
        } else if (buttons & 0x4000) {
            if (D_00249A70)
                func_146C18(machine, D_00249AEC);
            else
                func_146C00(machine, D_00249AEC);
        }
    }
}
