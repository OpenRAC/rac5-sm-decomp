/* RAC5 role
 * Symbol: func_0C0420
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C0278. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_07DEE0 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_001D4590 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C0420; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C0420 */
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

extern Menu D_001D4590;
extern int D_001D40E0;
extern int D_001D40E4;
extern int D_001D40E8;
extern unsigned char D_001D40DC;
extern unsigned char D_001D40ED;
extern unsigned char D_001C281C;
extern int D_001D4638;
extern int D_001D463C;
extern char D_001CFE30[];

extern int func_0CE750(void);
extern int func_124558(int unused);
extern int func_0B0760(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_025160(int a, int b);
extern int func_1245B8(void);
extern unsigned int func_07DEE0(int mask);
extern unsigned int func_0CD898(void);
extern unsigned int func_0CE208(void);
extern unsigned int func_0CD888(void);
extern void func_0CDB60(int a);
extern void func_0C03C0(void);
extern void func_0C0340(void);
extern void func_0234E0(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C00A8(void (*yes)(void), void (*no)(void));
extern int func_0B3820(int screen);
extern void func_0C0278(void);
extern int func_124890(void);
extern int func_0B0440(Menu *menu, unsigned int pad);
extern void func_027C20(void);
extern void func_0BD958(void);
extern void func_0BD9D0(void);
extern void func_019338(int a, int b);
extern int func_0ACDE8(int index);
extern void func_0C2178(int a);
extern int func_0A9898(char *p);
extern int func_0C01C8(void);
extern void func_0C0248(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0CD898() != 0) {
        if (func_0CE208() != 0) {
            int t = D_001D40E0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C0420(void)
{
    unsigned int pad;

    if (func_0CE750() != 0) {
        return;
    }
    if (func_124558(0) != 0) {
        if (func_025160(0x92, 0xFF) == 0) {
            func_0B0760(&D_001D4590, 0, 1, 1);
        } else {
            func_0B0760(&D_001D4590, 0, 0, 1);
        }
        if (func_1245B8() != 0) {
            func_0B0760(&D_001D4590, 1, 1, 1);
        } else {
            func_0B0760(&D_001D4590, 1, 0, 1);
        }
    } else {
        func_0B0760(&D_001D4590, 0, 0, 1);
        func_0B0760(&D_001D4590, 1, 0, 1);
    }
    pad = func_07DEE0(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0CD888()) {
        case 2:
            func_0CDB60(0);
            if (D_001D40E0 == 2) {
                D_001D40E0 = 4;
            }
            if (D_001D40E4 == 1) {
                D_001D4638 = func_124890();
                D_001D40E0 = 4;
                D_001D40E4 = 0;
            }
            if (D_001D40E8 == 1) {
                D_001D40E8 = 0;
            }
            break;
        case 1:
            if (D_001D40E4 == 1) {
                D_001D40E4 = 2;
                func_0CDB60(0);
                func_0C03C0();
            } else if (D_001D40E0 == 2) {
                func_0CDB60(0);
                func_0C0340();
            } else {
                func_0234E0();
                func_0CDB60(0);
                D_001C281C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_001D40DC = 1;
                func_0C00A8((void (*)(void))func_0C01C8, func_0C0248);
                func_0B3820(0x26);
            }
            break;
        case 0:
        default:
            func_0C0278();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0ACDE8(7);
        func_019338(4, 0);
    } else if (pad & 0x1000) {
        func_0ACDE8(0);
        func_0ACDE8(7);
        if (D_001D463C != 0) {
            func_0B3820(D_001D463C);
            D_001D463C = 0;
        } else {
            func_0B3820(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_001D4590.items[D_001D4590.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0BD958();
            } else if (action == 1001) {
                func_0BD9D0();
            } else if (action == 1002) {
                func_0C0278();
            } else if (action == 1003) {
                func_0C0278();
            } else if (action == 0) {
                func_019338(4, 0);
            } else {
                func_0ACDE8(6);
                if (action == 10) {
                    func_0C2178(6);
                }
                func_0B3820(action);
            }
            func_0ACDE8(1);
        }
    } else {
        if (D_001D40ED != 0 && D_001D40E4 == 0) {
            func_027C20();
            D_001D40ED = 0;
        }
        func_0B0440(&D_001D4590, pad);
    }
    D_001D4590.result = func_0A9898(D_001CFE30);
}
