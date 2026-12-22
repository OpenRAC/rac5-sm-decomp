/* RAC5 role
 * Symbol: func_11DDC8
 * Name: UpdateSaveScreen
 * Kind: descriptive
 * Subsystem: Menu / Save screen
 * Confidence: medium
 * Behavior: Runs one frame of a save screen; D_002D2938 holds the step. Step
 *   0 checks the card and either shows the wait message or asks for free
 *   space, step 1 waits, step 2 does the work and shows a retry prompt when it
 *   fails, step 3 handles the answer of that prompt, step 4 is the menu:
 *   button 0x1000 leaves, button 0x4000 opens the page of the selected item,
 *   everything else goes to the menu. At the end it stores the current blink
 *   colour in the menu.
 * Evidence: func_0C5B88 shows a message box and func_0C5690 returns its
 *   answer, func_10E8A8 returns a text by number, and the text with number
 *   0x6E2 is formatted with the needed space from func_10FA00.
 *   LEVEL_16:0x11DEF0 has the same steps with other texts. That the screen
 *   saves and does not load is read from the space check and is not proven.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11DDC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11DDC8 */
typedef struct {
    char pad_00[0xD0];
    int page_D0;
} Item;

typedef struct {
    char pad_00[0x1C];
    unsigned int colour_1C;
} Menu;

extern int D_002D2938;
extern char D_001AC8E0;
extern char D_002D2790[];
extern Menu D_001ADED8;
extern char D_0019E0B0[];

extern int sprintf(char *out, const char *format, ...);
extern int func_018598(int page, int flag);
extern unsigned int func_07A030(int mask);
extern unsigned int func_0A0918(void *blend);
extern int func_0A4590(int sound);
extern int func_0A7C38(Menu *menu, unsigned int buttons);
extern Item *func_0A8998(Menu *menu);
extern int func_0AB448(int page);
extern unsigned int func_0C5690(void);
extern unsigned int func_0C56A0(void);
extern void func_0C5968(int slot);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10E8A8(int key);
extern int func_10EFF0(int slot);
extern int func_10F070(void);
extern int func_10F1D0(int slot);
extern int func_10F418(int);
extern int func_10FA00(void);
extern void func_11EE68(void);
extern int func_11EE78(void);

static __inline__ void Close(void)
{
    if (func_0C56A0())
        func_0C5968(0);
}

static __inline__ void AskForSpace(void)
{
    int need = func_10FA00();

    sprintf(D_002D2790, func_10E8A8(0x6E2), need);
    func_0C5B88(2, D_002D2790, func_10E8A8(0x218), 0);
}

void func_11DDC8(void)
{
    unsigned int buttons = func_07A030(0x6B10);
    unsigned int answer;
    Item *item;

    switch (D_002D2938) {
    case 0:
        if (func_10F1D0(0)) {
            func_0C5B88(0, func_10E8A8(0x6ED), 0, 0);
            D_002D2938 = 1;
        } else {
            AskForSpace();
            if (func_0C5690() == 2) {
                Close();
                func_018598(0, 1);
            }
        }
        break;
    case 1:
        if (((int (*)(void))func_10F418)()) {
            D_001AC8E0 = 1;
            func_0C5B88(0, func_10E8A8(0x6ED), 0, 0);
            D_002D2938 = 2;
        } else if (func_10F070()) {
            func_0C5B88(3, func_10E8A8(0x6E7), func_10E8A8(0x712), func_10E8A8(0x218));
            D_002D2938 = 3;
        } else if (func_11EE78() == 0) {
            AskForSpace();
            D_002D2938 = 0;
        }
        break;
    case 2:
        D_001AC8E0 = 1;
        func_0C5B88(0, func_10E8A8(0x6ED), 0, 0);
        if (func_10EFF0(1) == 0) {
            D_001AC8E0 = 0;
            if (func_10F070()) {
                func_0C5B88(3, func_10E8A8(0x6E7), func_10E8A8(0x712), func_10E8A8(0x218));
                D_002D2938 = 3;
            } else {
                Close();
                func_11EE68();
                D_002D2938 = 4;
            }
        }
        break;
    case 3:
        if (func_10F1D0(0) == 0) {
            AskForSpace();
            D_002D2938 = 0;
        } else {
            func_0C5B88(3, func_10E8A8(0x6E7), func_10E8A8(0x712), func_10E8A8(0x218));
            answer = func_0C5690();
            if (answer == 1) {
                func_0C5B88(0, func_10E8A8(0x6ED), 0, 0);
                D_002D2938 = answer;
            } else if (answer == 2) {
                Close();
                func_018598(0x14, 1);
            }
        }
        break;
    case 4:
        if (func_11EE78() == 0) {
            D_002D2938 = 0;
        } else if (buttons & 0x1000) {
            func_0A4590(7);
            func_018598(0, 1);
        } else if (buttons & 0x4000) {
            item = func_0A8998(&D_001ADED8);
            if (item != 0) {
                func_0A4590(1);
                func_0A4590(6);
                func_0AB448(item->page_D0);
            }
        } else {
            func_0A7C38(&D_001ADED8, buttons);
        }
        break;
    }
    D_001ADED8.colour_1C = func_0A0918(D_0019E0B0);
}
