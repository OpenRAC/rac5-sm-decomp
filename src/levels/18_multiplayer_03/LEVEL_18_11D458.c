/* RAC5 role
 * Symbol: func_11D458
 * Name: UpdateSaveScreen
 * Kind: descriptive
 * Subsystem: Menu / Save screen
 * Confidence: medium
 * Behavior: Runs one frame of a save screen; D_002E19B8 holds the step. Step
 *   0 checks the card and either shows the wait message or asks for free
 *   space, step 1 waits, step 2 does the work and shows a retry prompt when it
 *   fails, step 3 handles the answer of that prompt, step 4 is the menu:
 *   button 0x1000 leaves, button 0x4000 opens the page of the selected item,
 *   everything else goes to the menu. At the end it stores the current blink
 *   colour in the menu.
 * Evidence: func_0C5620 shows a message box and func_0C5128 returns its
 *   answer, func_10DFE0 returns a text by number, and the text with number
 *   0x6E2 is formatted with the needed space from func_10F138.
 *   LEVEL_16:0x11DEF0 has the same steps with other texts. That the screen
 *   saves and does not load is read from the space check and is not proven.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11D458; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11D458 */
typedef struct {
    char pad_00[0xD0];
    int page_D0;
} Item;

typedef struct {
    char pad_00[0x1C];
    unsigned int colour_1C;
} Menu;

extern int D_002E19B8;
extern char D_001BA768;
extern char D_002E1810[];
extern Menu D_001BBD60;
extern char D_001ABF30[];

extern int sprintf(char *out, const char *format, ...);
extern int func_018260(int page, int flag);
extern unsigned int func_078F38(int mask);
extern unsigned int func_0A0430(void *blend);
extern int func_0A40A8(int sound);
extern int func_0A76D0(Menu *menu, unsigned int buttons);
extern Item *func_0A8430(Menu *menu);
extern int func_0AAEE0(int page);
extern unsigned int func_0C5128(void);
extern unsigned int func_0C5138(void);
extern void func_0C5400(int slot);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern char *func_10DFE0(int key);
extern int func_10E728(int slot);
extern int func_10E7A8(void);
extern int func_10E908(int slot);
extern int func_10EB50(int);
extern int func_10F138(void);
extern void func_11E4F8(void);
extern int func_11E508(void);

static __inline__ void Close(void)
{
    if (func_0C5138())
        func_0C5400(0);
}

static __inline__ void AskForSpace(void)
{
    int need = func_10F138();

    sprintf(D_002E1810, func_10DFE0(0x6E2), need);
    func_0C5620(2, D_002E1810, func_10DFE0(0x218), 0);
}

void func_11D458(void)
{
    unsigned int buttons = func_078F38(0x6B10);
    unsigned int answer;
    Item *item;

    switch (D_002E19B8) {
    case 0:
        if (func_10E908(0)) {
            func_0C5620(0, func_10DFE0(0x6ED), 0, 0);
            D_002E19B8 = 1;
        } else {
            AskForSpace();
            if (func_0C5128() == 2) {
                Close();
                func_018260(0, 1);
            }
        }
        break;
    case 1:
        if (((int (*)(void))func_10EB50)()) {
            D_001BA768 = 1;
            func_0C5620(0, func_10DFE0(0x6ED), 0, 0);
            D_002E19B8 = 2;
        } else if (func_10E7A8()) {
            func_0C5620(3, func_10DFE0(0x6E7), func_10DFE0(0x712), func_10DFE0(0x218));
            D_002E19B8 = 3;
        } else if (func_11E508() == 0) {
            AskForSpace();
            D_002E19B8 = 0;
        }
        break;
    case 2:
        D_001BA768 = 1;
        func_0C5620(0, func_10DFE0(0x6ED), 0, 0);
        if (func_10E728(1) == 0) {
            D_001BA768 = 0;
            if (func_10E7A8()) {
                func_0C5620(3, func_10DFE0(0x6E7), func_10DFE0(0x712), func_10DFE0(0x218));
                D_002E19B8 = 3;
            } else {
                Close();
                func_11E4F8();
                D_002E19B8 = 4;
            }
        }
        break;
    case 3:
        if (func_10E908(0) == 0) {
            AskForSpace();
            D_002E19B8 = 0;
        } else {
            func_0C5620(3, func_10DFE0(0x6E7), func_10DFE0(0x712), func_10DFE0(0x218));
            answer = func_0C5128();
            if (answer == 1) {
                func_0C5620(0, func_10DFE0(0x6ED), 0, 0);
                D_002E19B8 = answer;
            } else if (answer == 2) {
                Close();
                func_018260(0x14, 1);
            }
        }
        break;
    case 4:
        if (func_11E508() == 0) {
            D_002E19B8 = 0;
        } else if (buttons & 0x1000) {
            func_0A40A8(7);
            func_018260(0, 1);
        } else if (buttons & 0x4000) {
            item = func_0A8430(&D_001BBD60);
            if (item != 0) {
                func_0A40A8(1);
                func_0A40A8(6);
                func_0AAEE0(item->page_D0);
            }
        } else {
            func_0A76D0(&D_001BBD60, buttons);
        }
        break;
    }
    D_001BBD60.colour_1C = func_0A0430(D_001ABF30);
}
