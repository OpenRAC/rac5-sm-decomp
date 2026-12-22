/* RAC5 role
 * Symbol: func_0C5BA0
 * Name: HandleSaveMenuListInput
 * Kind: descriptive
 * Subsystem: Frontend / Save menu
 * Confidence: medium
 * Behavior: State handler. Goes to state 0x1C when func_12E570 reports
 *   saving is blocked and to state 0x1A when func_12E758 returns 0. For three
 *   memory card conditions it clears the highlighted row and either stores a
 *   message text and goes to state 6 or goes to the return state. Otherwise it
 *   reads the pressed buttons: up and down move the row between 0 and 3 with
 *   wrap, play a sound and reset the list, and the other buttons select the
 *   next state.
 * Evidence: func_131058 is the state setter of the menu machine; D_001EFFA4
 *   is the text shown by the prompt state and D_001EFFAC is set together with
 *   the memory card operation mode. The names of the individual states are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C5BA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C5BA0 */
extern int D_001EFFAC;
extern unsigned char D_001EFF30;
extern int D_001EFF1C;
extern int D_001EFF94;
extern int D_001EFFA4;
extern int D_001EFFA8;
extern int D_001EFF58[];

extern int func_12E570(int unused);
extern int func_12E758(int unused);
extern int func_12E850(void);
extern unsigned int func_12E778(void);
extern int func_12E870(void);
extern int func_12DE28(int id);
extern void func_131040(int *machine, int state);
extern void func_131058(int *machine, int state);
extern unsigned int func_085978(int mask);
extern int func_0B45C8(int index);
extern void func_0B11A0(int *list);

static __inline__ void Leave(int *machine, int text)
{
    int state = D_001EFFAC;

    D_001EFF1C = 0;
    if (state == 4) {
        D_001EFFA4 = func_12DE28(text);
        D_001EFFA8 = 0x1E;
        func_131058(machine, 6);
    } else if (D_001EFF30) {
        func_131058(machine, state);
    } else {
        func_131040(machine, state);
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

void func_0C5BA0(int *machine)
{
    unsigned int buttons;

    if (func_12E570(1)) {
        func_131040(machine, 0x1C);
    } else if (func_12E758(0) == 0) {
        func_131058(machine, 0x1A);
    } else if (((int (*)(int unused))func_12E850)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (((unsigned int (*)(int unused))func_12E778)(0) == 0) {
        Leave(machine, 0xA65);
    } else if (func_12E870()) {
        Leave(machine, 0xA68);
    } else {
        buttons = func_085978(0x6B10);
        if (buttons & 8) {
            if (D_001EFF30) {
                D_001EFF94 = 0x1D;
                func_131058(machine, 0x13);
            } else {
                func_131058(machine, 0x1F);
            }
        } else if (buttons & 0x1000) {
            if (D_001EFF30) {
                D_001EFF94 = 0x1D;
                func_131058(machine, 0x13);
            } else {
                func_131058(machine, 0x1E);
            }
        } else if (buttons & 0x10) {
            func_0B45C8(8);
            PreviousRow(&D_001EFF1C, 0, 3);
            func_0B11A0(D_001EFF58);
        } else if (buttons & 0x40) {
            func_0B45C8(8);
            NextRow(&D_001EFF1C, 0, 3);
            func_0B11A0(D_001EFF58);
        } else if (buttons & 0x4000) {
            if (D_001EFF30)
                func_131058(machine, D_001EFFAC);
            else
                func_131040(machine, D_001EFFAC);
        }
    }
}
