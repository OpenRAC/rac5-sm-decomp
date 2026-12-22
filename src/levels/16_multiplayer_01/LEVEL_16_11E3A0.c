/* RAC5 role
 * Symbol: func_11E3A0
 * Name: UpdateSaveScreen
 * Kind: descriptive
 * Subsystem: Menu / Save screen
 * Confidence: medium
 * Behavior: Runs one frame of a save screen; D_002E1638 holds the step. Step
 *   0 checks the card and either shows the wait message or asks for free
 *   space, step 1 waits, step 2 does the work and shows a retry prompt when it
 *   fails, step 3 handles the answer of that prompt, step 4 is the menu:
 *   button 0x1000 leaves, button 0x4000 opens the page of the selected item,
 *   everything else goes to the menu. At the end it stores the current blink
 *   colour in the menu.
 * Evidence: func_0C6648 shows a message box and func_0C6150 returns its
 *   answer, func_10F330 returns a text by number, and the text with number
 *   0x6E2 is formatted with the needed space from func_110488.
 *   LEVEL_16:0x11DEF0 has the same steps with other texts. That the screen
 *   saves and does not load is read from the space check and is not proven.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11E3A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11E3A0 */
typedef struct {
    char pad_00[0xD0];
    int page_D0;
} Item;

typedef struct {
    char pad_00[0x1C];
    unsigned int colour_1C;
} Menu;

extern int D_002E1638;
extern char D_001B92E8;
extern char D_002E1490[];
extern Menu D_001BA8E0;
extern char D_001AAAB0[];

extern int sprintf(char *out, const char *format, ...);
extern int func_018C18(int page, int flag);
extern unsigned int func_0795B8(int mask);
extern unsigned int func_0A1420(void *blend);
extern int func_0A50B0(int sound);
extern int func_0A86F8(Menu *menu, unsigned int buttons);
extern Item *func_0A9458(Menu *menu);
extern int func_0ABF08(int page);
extern unsigned int func_0C6150(void);
extern unsigned int func_0C6160(void);
extern void func_0C6428(int slot);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10F330(int key);
extern int func_10FA78(int slot);
extern int func_10FAF8(void);
extern int func_10FC58(int slot);
extern int func_10FEA0(int);
extern int func_110488(void);
extern void func_11F440(void);
extern int func_11F450(void);

static __inline__ void Close(void)
{
    if (func_0C6160())
        func_0C6428(0);
}

static __inline__ void AskForSpace(void)
{
    int need = func_110488();

    sprintf(D_002E1490, func_10F330(0x6E2), need);
    func_0C6648(2, D_002E1490, func_10F330(0x218), 0);
}

void func_11E3A0(void)
{
    unsigned int buttons = func_0795B8(0x6B10);
    unsigned int answer;
    Item *item;

    switch (D_002E1638) {
    case 0:
        if (func_10FC58(0)) {
            func_0C6648(0, func_10F330(0x6ED), 0, 0);
            D_002E1638 = 1;
        } else {
            AskForSpace();
            if (func_0C6150() == 2) {
                Close();
                func_018C18(0, 1);
            }
        }
        break;
    case 1:
        if (((int (*)(void))func_10FEA0)()) {
            D_001B92E8 = 1;
            func_0C6648(0, func_10F330(0x6ED), 0, 0);
            D_002E1638 = 2;
        } else if (func_10FAF8()) {
            func_0C6648(3, func_10F330(0x6E7), func_10F330(0x712), func_10F330(0x218));
            D_002E1638 = 3;
        } else if (func_11F450() == 0) {
            AskForSpace();
            D_002E1638 = 0;
        }
        break;
    case 2:
        D_001B92E8 = 1;
        func_0C6648(0, func_10F330(0x6ED), 0, 0);
        if (func_10FA78(1) == 0) {
            D_001B92E8 = 0;
            if (func_10FAF8()) {
                func_0C6648(3, func_10F330(0x6E7), func_10F330(0x712), func_10F330(0x218));
                D_002E1638 = 3;
            } else {
                Close();
                func_11F440();
                D_002E1638 = 4;
            }
        }
        break;
    case 3:
        if (func_10FC58(0) == 0) {
            AskForSpace();
            D_002E1638 = 0;
        } else {
            func_0C6648(3, func_10F330(0x6E7), func_10F330(0x712), func_10F330(0x218));
            answer = func_0C6150();
            if (answer == 1) {
                func_0C6648(0, func_10F330(0x6ED), 0, 0);
                D_002E1638 = answer;
            } else if (answer == 2) {
                Close();
                func_018C18(0x14, 1);
            }
        }
        break;
    case 4:
        if (func_11F450() == 0) {
            D_002E1638 = 0;
        } else if (buttons & 0x1000) {
            func_0A50B0(7);
            func_018C18(0, 1);
        } else if (buttons & 0x4000) {
            item = func_0A9458(&D_001BA8E0);
            if (item != 0) {
                func_0A50B0(1);
                func_0A50B0(6);
                func_0ABF08(item->page_D0);
            }
        } else {
            func_0A86F8(&D_001BA8E0, buttons);
        }
        break;
    }
    D_001BA8E0.colour_1C = func_0A1420(D_001AAAB0);
}
