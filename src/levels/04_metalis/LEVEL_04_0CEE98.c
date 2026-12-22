/* RAC5 role
 * Symbol: func_0CEE98
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0CECF0. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_08B2B8 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_0021A650 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CEE98; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CEE98 */
typedef struct Item {
    char pad_00[0xCC];
    unsigned char enabled;
    char pad_CD[3];
    int action;
} Item;

typedef struct Menu {
    Item **items;
    int count;
    int index;
    char pad_0C[0x10];
    int result;
} Menu;

extern Menu D_0021A650;
extern int D_0021A1A0;
extern int D_0021A1A4;
extern int D_0021A1A8;
extern unsigned char D_0021A19C;
extern unsigned char D_0021A1AD;
extern unsigned char D_0020859C;
extern int D_0021A6F8;
extern int D_0021A6FC;
extern char D_00215EF0[];

extern int func_0DD1E0(void);
extern int func_13F260(int unused);
extern int func_0BF1A8(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_027098(int a, int b);
extern int func_13F2C0(void);
extern unsigned int func_08B2B8(int mask);
extern unsigned int func_0DC318(void);
extern unsigned int func_0DCC88(void);
extern unsigned int func_0DC308(void);
extern void func_0DC5E0(int a);
extern void func_0CEE38(void);
extern void func_0CEDB8(void);
extern void func_025118(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0CEB20(void (*yes)(void), void (*no)(void));
extern int func_0C2298(int screen);
extern void func_0CECF0(void);
extern int func_13F598(void);
extern int func_0BEE88(Menu *menu, unsigned int pad);
extern void func_029B58(void);
extern void func_0CC3D0(void);
extern void func_0CC448(void);
extern void func_01A4A8(int a, int b);
extern int func_0BB828(int index);
extern void func_0D0BD8(int a);
extern int func_0B8068(char *p);
extern int func_0CEC40(void);
extern void func_0CECC0(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0DC318() != 0) {
        if (func_0DCC88() != 0) {
            int t = D_0021A1A0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0CEE98(void)
{
    unsigned int pad;

    if (func_0DD1E0() != 0) {
        return;
    }
    if (func_13F260(0) != 0) {
        if (func_027098(0x92, 0xFF) == 0) {
            func_0BF1A8(&D_0021A650, 0, 1, 1);
        } else {
            func_0BF1A8(&D_0021A650, 0, 0, 1);
        }
        if (func_13F2C0() != 0) {
            func_0BF1A8(&D_0021A650, 1, 1, 1);
        } else {
            func_0BF1A8(&D_0021A650, 1, 0, 1);
        }
    } else {
        func_0BF1A8(&D_0021A650, 0, 0, 1);
        func_0BF1A8(&D_0021A650, 1, 0, 1);
    }
    pad = func_08B2B8(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0DC308()) {
        case 2:
            func_0DC5E0(0);
            if (D_0021A1A0 == 2) {
                D_0021A1A0 = 4;
            }
            if (D_0021A1A4 == 1) {
                D_0021A6F8 = func_13F598();
                D_0021A1A0 = 4;
                D_0021A1A4 = 0;
            }
            if (D_0021A1A8 == 1) {
                D_0021A1A8 = 0;
            }
            break;
        case 1:
            if (D_0021A1A4 == 1) {
                D_0021A1A4 = 2;
                func_0DC5E0(0);
                func_0CEE38();
            } else if (D_0021A1A0 == 2) {
                func_0DC5E0(0);
                func_0CEDB8();
            } else {
                func_025118();
                func_0DC5E0(0);
                D_0020859C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_0021A19C = 1;
                func_0CEB20((void (*)(void))func_0CEC40, func_0CECC0);
                func_0C2298(0x26);
            }
            break;
        case 0:
        default:
            func_0CECF0();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0BB828(7);
        func_01A4A8(4, 0);
    } else if (pad & 0x1000) {
        func_0BB828(0);
        func_0BB828(7);
        if (D_0021A6FC != 0) {
            func_0C2298(D_0021A6FC);
            D_0021A6FC = 0;
        } else {
            func_0C2298(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_0021A650.items[D_0021A650.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0CC3D0();
            } else if (action == 1001) {
                func_0CC448();
            } else if (action == 1002) {
                func_0CECF0();
            } else if (action == 1003) {
                func_0CECF0();
            } else if (action == 0) {
                func_01A4A8(4, 0);
            } else {
                func_0BB828(6);
                if (action == 10) {
                    func_0D0BD8(6);
                }
                func_0C2298(action);
            }
            func_0BB828(1);
        }
    } else {
        if (D_0021A1AD != 0 && D_0021A1A4 == 0) {
            func_029B58();
            D_0021A1AD = 0;
        }
        func_0BEE88(&D_0021A650, pad);
    }
    D_0021A650.result = func_0B8068(D_00215EF0);
}
