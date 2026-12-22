/* RAC5 role
 * Symbol: func_11ED08
 * Name: UpdateSaveScreen
 * Kind: descriptive
 * Subsystem: Menu / Save screen
 * Confidence: medium
 * Behavior: Runs one frame of a save screen; D_002E17B8 holds the step. Step
 *   0 checks the card and either shows the wait message or asks for free
 *   space, step 1 waits, step 2 does the work and shows a retry prompt when it
 *   fails, step 3 handles the answer of that prompt, step 4 is the menu:
 *   button 0x1000 leaves, button 0x4000 opens the page of the selected item,
 *   everything else goes to the menu. At the end it stores the current blink
 *   colour in the menu.
 * Evidence: func_0C5F20 shows a message box and func_0C5A28 returns its
 *   answer, func_10F9D0 returns a text by number, and the text with number
 *   0x6E2 is formatted with the needed space from func_110B28.
 *   LEVEL_16:0x11DEF0 has the same steps with other texts. That the screen
 *   saves and does not load is read from the space check and is not proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11ED08; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11ED08 */
typedef struct {
    char pad_00[0xD0];
    int page_D0;
} Item;

typedef struct {
    char pad_00[0x1C];
    unsigned int colour_1C;
} Menu;

extern int D_002E17B8;
extern char D_001BA460;
extern char D_002E1610[];
extern Menu D_001BBA58;
extern char D_001ABC30[];

extern int sprintf(char *out, const char *format, ...);
extern int func_018918(int page, int flag);
extern unsigned int func_079AA0(int mask);
extern unsigned int func_0A0CB0(void *blend);
extern int func_0A4928(int sound);
extern int func_0A7FD0(Menu *menu, unsigned int buttons);
extern Item *func_0A8D30(Menu *menu);
extern int func_0AB7E0(int page);
extern unsigned int func_0C5A28(void);
extern unsigned int func_0C5A38(void);
extern void func_0C5D00(int slot);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10F9D0(int key);
extern int func_110118(int slot);
extern int func_110198(void);
extern int func_1102F8(int slot);
extern int func_110540(int);
extern int func_110B28(void);
extern void func_11FDA8(void);
extern int func_11FDB8(void);

static __inline__ void Close(void)
{
    if (func_0C5A38())
        func_0C5D00(0);
}

static __inline__ void AskForSpace(void)
{
    int need = func_110B28();

    sprintf(D_002E1610, func_10F9D0(0x6E2), need);
    func_0C5F20(2, D_002E1610, func_10F9D0(0x218), 0);
}

void func_11ED08(void)
{
    unsigned int buttons = func_079AA0(0x6B10);
    unsigned int answer;
    Item *item;

    switch (D_002E17B8) {
    case 0:
        if (func_1102F8(0)) {
            func_0C5F20(0, func_10F9D0(0x6ED), 0, 0);
            D_002E17B8 = 1;
        } else {
            AskForSpace();
            if (func_0C5A28() == 2) {
                Close();
                func_018918(0, 1);
            }
        }
        break;
    case 1:
        if (((int (*)(void))func_110540)()) {
            D_001BA460 = 1;
            func_0C5F20(0, func_10F9D0(0x6ED), 0, 0);
            D_002E17B8 = 2;
        } else if (func_110198()) {
            func_0C5F20(3, func_10F9D0(0x6E7), func_10F9D0(0x712), func_10F9D0(0x218));
            D_002E17B8 = 3;
        } else if (func_11FDB8() == 0) {
            AskForSpace();
            D_002E17B8 = 0;
        }
        break;
    case 2:
        D_001BA460 = 1;
        func_0C5F20(0, func_10F9D0(0x6ED), 0, 0);
        if (func_110118(1) == 0) {
            D_001BA460 = 0;
            if (func_110198()) {
                func_0C5F20(3, func_10F9D0(0x6E7), func_10F9D0(0x712), func_10F9D0(0x218));
                D_002E17B8 = 3;
            } else {
                Close();
                func_11FDA8();
                D_002E17B8 = 4;
            }
        }
        break;
    case 3:
        if (func_1102F8(0) == 0) {
            AskForSpace();
            D_002E17B8 = 0;
        } else {
            func_0C5F20(3, func_10F9D0(0x6E7), func_10F9D0(0x712), func_10F9D0(0x218));
            answer = func_0C5A28();
            if (answer == 1) {
                func_0C5F20(0, func_10F9D0(0x6ED), 0, 0);
                D_002E17B8 = answer;
            } else if (answer == 2) {
                Close();
                func_018918(0x14, 1);
            }
        }
        break;
    case 4:
        if (func_11FDB8() == 0) {
            D_002E17B8 = 0;
        } else if (buttons & 0x1000) {
            func_0A4928(7);
            func_018918(0, 1);
        } else if (buttons & 0x4000) {
            item = func_0A8D30(&D_001BBA58);
            if (item != 0) {
                func_0A4928(1);
                func_0A4928(6);
                func_0AB7E0(item->page_D0);
            }
        } else {
            func_0A7FD0(&D_001BBA58, buttons);
        }
        break;
    }
    D_001BBA58.colour_1C = func_0A0CB0(D_001ABC30);
}
