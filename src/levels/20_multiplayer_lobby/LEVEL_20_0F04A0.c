/* RAC5 role
 * Symbol: func_0F04A0
 * Name: UpdateSaveScreen
 * Kind: descriptive
 * Subsystem: Menu / Save screen
 * Confidence: medium
 * Behavior: Runs one frame of a save screen; D_00204B90 holds the step. Step
 *   0 checks the card and either shows the wait message or asks for free
 *   space, step 1 waits, step 2 does the work and shows a retry prompt when it
 *   fails, step 3 handles the answer of that prompt, step 4 is the menu:
 *   button 0x1000 leaves, button 0x4000 opens the page of the selected item,
 *   everything else goes to the menu. At the end it stores the current blink
 *   colour in the menu.
 * Evidence: func_0B0B78 shows a message box and func_0B0680 returns its
 *   answer, func_0E2118 returns a text by number, and the text with number
 *   0x6E2 is formatted with the needed space from func_0E3270.
 *   LEVEL_16:0x11DEF0 has the same steps with other texts. That the screen
 *   saves and does not load is read from the space check and is not proven.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0F04A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0F04A0 */
typedef struct {
    char pad_00[0xD0];
    int page_D0;
} Item;

typedef struct {
    char pad_00[0x1C];
    unsigned int colour_1C;
} Menu;

extern int D_00204B90;
extern char D_0011B988;
extern char D_002049E8[];
extern Menu D_0011CF80;
extern char D_0010D190[];

extern int sprintf(char *out, const char *format, ...);
extern int func_0169D0(int page, int flag);
extern unsigned int func_067228(int mask);
extern unsigned int func_08BB18(void *blend);
extern int func_08F6B0(int sound);
extern int func_092C28(Menu *menu, unsigned int buttons);
extern Item *func_093988(Menu *menu);
extern int func_096438(int page);
extern unsigned int func_0B0680(void);
extern unsigned int func_0B0690(void);
extern void func_0B0958(int slot);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_0E2118(int key);
extern int func_0E2860(int slot);
extern int func_0E28E0(void);
extern int func_0E2A40(int slot);
extern int func_0E2C88(int);
extern int func_0E3270(void);
extern void func_0F1540(void);
extern int func_0F1550(void);

static __inline__ void Close(void)
{
    if (func_0B0690())
        func_0B0958(0);
}

static __inline__ void AskForSpace(void)
{
    int need = func_0E3270();

    sprintf(D_002049E8, func_0E2118(0x6E2), need);
    func_0B0B78(2, D_002049E8, func_0E2118(0x218), 0);
}

void func_0F04A0(void)
{
    unsigned int buttons = func_067228(0x6B10);
    unsigned int answer;
    Item *item;

    switch (D_00204B90) {
    case 0:
        if (func_0E2A40(0)) {
            func_0B0B78(0, func_0E2118(0x6ED), 0, 0);
            D_00204B90 = 1;
        } else {
            AskForSpace();
            if (func_0B0680() == 2) {
                Close();
                func_0169D0(0, 1);
            }
        }
        break;
    case 1:
        if (((int (*)(void))func_0E2C88)()) {
            D_0011B988 = 1;
            func_0B0B78(0, func_0E2118(0x6ED), 0, 0);
            D_00204B90 = 2;
        } else if (func_0E28E0()) {
            func_0B0B78(3, func_0E2118(0x6E7), func_0E2118(0x712), func_0E2118(0x218));
            D_00204B90 = 3;
        } else if (func_0F1550() == 0) {
            AskForSpace();
            D_00204B90 = 0;
        }
        break;
    case 2:
        D_0011B988 = 1;
        func_0B0B78(0, func_0E2118(0x6ED), 0, 0);
        if (func_0E2860(1) == 0) {
            D_0011B988 = 0;
            if (func_0E28E0()) {
                func_0B0B78(3, func_0E2118(0x6E7), func_0E2118(0x712), func_0E2118(0x218));
                D_00204B90 = 3;
            } else {
                Close();
                func_0F1540();
                D_00204B90 = 4;
            }
        }
        break;
    case 3:
        if (func_0E2A40(0) == 0) {
            AskForSpace();
            D_00204B90 = 0;
        } else {
            func_0B0B78(3, func_0E2118(0x6E7), func_0E2118(0x712), func_0E2118(0x218));
            answer = func_0B0680();
            if (answer == 1) {
                func_0B0B78(0, func_0E2118(0x6ED), 0, 0);
                D_00204B90 = answer;
            } else if (answer == 2) {
                Close();
                func_0169D0(0x14, 1);
            }
        }
        break;
    case 4:
        if (func_0F1550() == 0) {
            D_00204B90 = 0;
        } else if (buttons & 0x1000) {
            func_08F6B0(7);
            func_0169D0(0, 1);
        } else if (buttons & 0x4000) {
            item = func_093988(&D_0011CF80);
            if (item != 0) {
                func_08F6B0(1);
                func_08F6B0(6);
                func_096438(item->page_D0);
            }
        } else {
            func_092C28(&D_0011CF80, buttons);
        }
        break;
    }
    D_0011CF80.colour_1C = func_08BB18(D_0010D190);
}
