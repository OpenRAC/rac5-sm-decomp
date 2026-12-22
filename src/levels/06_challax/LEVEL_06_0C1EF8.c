/* RAC5 role
 * Symbol: func_0C1EF8
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_1292C8 reports
 *   saving is blocked and to state 0x1A when func_1294B0 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_12BDB0 is the state setter of the menu machine; D_001EFB24
 *   is the text shown by the prompt state and D_001EFB2C is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C1EF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C1EF8 */
extern int D_001EFB2C;
extern unsigned char D_001EFAB0;
extern int D_001EFA9C;
extern int D_001EFB14;
extern int D_001EFB24;
extern int D_001EFB28;
extern int D_001EFAD8[];

extern int func_1292C8(int unused);
extern int func_1294B0(int unused);
extern int func_1295A8(void);
extern unsigned int func_1294D0(void);
extern int func_1295C8(void);
extern int func_128B80(int id);
extern void func_12BD98(int *machine, int state);
extern void func_12BDB0(int *machine, int state);
extern unsigned int func_080E98(int mask);
extern int func_0B0848(int index);
extern void func_0AD420(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001EFB2C;

    D_001EFA9C = 0;
    if (state == 4) {
        D_001EFB24 = func_128B80(text);
        D_001EFB28 = 0x1E;
        func_12BDB0(machine, 6);
    } else if (D_001EFAB0) {
        func_12BDB0(machine, state);
    } else {
        func_12BD98(machine, state);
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

void func_0C1EF8(int *machine)
{
    unsigned int buttons;

    if (func_1292C8(1)) {
        func_12BD98(machine, 0x1C);
    } else if (func_1294B0(0) == 0) {
        func_12BDB0(machine, 0x1A);
    } else if (((int (*)(int unused))func_1295A8)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_1294D0)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_1295C8()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_080E98(0x6B10);
        if (buttons & 8) {
            if (D_001EFAB0) {
                D_001EFB14 = 0x1D;
                func_12BDB0(machine, 0x13);
            } else {
                func_12BDB0(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001EFAB0) {
                D_001EFB14 = 0x1D;
                func_12BDB0(machine, 0x13);
            } else {
                func_12BDB0(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B0848(8);
            PreviousRow(&D_001EFA9C, 0, 3);
            func_0AD420(D_001EFAD8);
        } else if (buttons & 0x40) {
            func_0B0848(8);
            NextRow(&D_001EFA9C, 0, 3);
            func_0AD420(D_001EFAD8);
        } else if (buttons & 0x4000) {
            if (D_001EFAB0)
                func_12BDB0(machine, D_001EFB2C);
            else
                func_12BD98(machine, D_001EFB2C);
        }
    }
}
