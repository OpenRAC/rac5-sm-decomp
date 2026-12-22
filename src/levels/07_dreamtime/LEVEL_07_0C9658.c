/* RAC5 role
 * Symbol: func_0C9658
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_135BF8 reports
 *   saving is blocked and to state 0x1A when func_135DE0 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_1386E0 is the state setter of the menu machine; D_00214F24
 *   is the text shown by the prompt state and D_00214F2C is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C9658; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C9658 */
extern int D_00214F2C;
extern unsigned char D_00214EB0;
extern int D_00214E9C;
extern int D_00214F14;
extern int D_00214F24;
extern int D_00214F28;
extern int D_00214ED8[];

extern int func_135BF8(int unused);
extern int func_135DE0(int unused);
extern int func_135ED8(void);
extern unsigned int func_135E00(void);
extern int func_135EF8(void);
extern int func_1354B0(int id);
extern void func_1386C8(int *machine, int state);
extern void func_1386E0(int *machine, int state);
extern unsigned int func_08A0F0(int mask);
extern int func_0B8080(int index);
extern void func_0B4C40(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_00214F2C;

    D_00214E9C = 0;
    if (state == 4) {
        D_00214F24 = func_1354B0(text);
        D_00214F28 = 0x1E;
        func_1386E0(machine, 6);
    } else if (D_00214EB0) {
        func_1386E0(machine, state);
    } else {
        func_1386C8(machine, state);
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

void func_0C9658(int *machine)
{
    unsigned int buttons;

    if (func_135BF8(1)) {
        func_1386C8(machine, 0x1C);
    } else if (func_135DE0(0) == 0) {
        func_1386E0(machine, 0x1A);
    } else if (((int (*)(int unused))func_135ED8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_135E00)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_135EF8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_08A0F0(0x6B10);
        if (buttons & 8) {
            if (D_00214EB0) {
                D_00214F14 = 0x1D;
                func_1386E0(machine, 0x13);
            } else {
                func_1386E0(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_00214EB0) {
                D_00214F14 = 0x1D;
                func_1386E0(machine, 0x13);
            } else {
                func_1386E0(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B8080(8);
            PreviousRow(&D_00214E9C, 0, 3);
            func_0B4C40(D_00214ED8);
        } else if (buttons & 0x40) {
            func_0B8080(8);
            NextRow(&D_00214E9C, 0, 3);
            func_0B4C40(D_00214ED8);
        } else if (buttons & 0x4000) {
            if (D_00214EB0)
                func_1386E0(machine, D_00214F2C);
            else
                func_1386C8(machine, D_00214F2C);
        }
    }
}
