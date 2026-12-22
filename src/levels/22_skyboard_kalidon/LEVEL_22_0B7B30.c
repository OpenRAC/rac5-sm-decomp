/* RAC5 role
 * Symbol: func_0B7B30
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0B7988. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_079438 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00160510 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B7B30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B7B30 */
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

extern Menu D_00160510;
extern int D_00160060;
extern int D_00160064;
extern int D_00160068;
extern unsigned char D_0016005C;
extern unsigned char D_0016006D;
extern unsigned char D_0014E79C;
extern int D_001605B8;
extern int D_001605BC;
extern char D_0015BDB0[];

extern int func_0C5E60(void);
extern int func_10A2B0(int unused);
extern int func_0A7E70(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_021D98(int a, int b);
extern int func_10A310(void);
extern unsigned int func_079438(int mask);
extern unsigned int func_0C4FA8(void);
extern unsigned int func_0C5918(void);
extern unsigned int func_0C4F98(void);
extern void func_0C5270(int a);
extern void func_0B7AD0(void);
extern void func_0B7A50(void);
extern void func_020278(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0B77B8(void (*yes)(void), void (*no)(void));
extern int func_0AAF30(int screen);
extern void func_0B7988(void);
extern int func_10A5E8(void);
extern int func_0A7B50(Menu *menu, unsigned int pad);
extern void func_024648(void);
extern void func_0B5068(void);
extern void func_0B50E0(void);
extern void func_016E40(int a, int b);
extern int func_0A4570(int index);
extern void func_0B9888(int a);
extern int func_0A1138(char *p);
extern int func_0B78D8(void);
extern void func_0B7958(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0C4FA8() != 0) {
        if (func_0C5918() != 0) {
            int t = D_00160060 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0B7B30(void)
{
    unsigned int pad;

    if (func_0C5E60() != 0) {
        return;
    }
    if (func_10A2B0(0) != 0) {
        if (func_021D98(0x92, 0xFF) == 0) {
            func_0A7E70(&D_00160510, 0, 1, 1);
        } else {
            func_0A7E70(&D_00160510, 0, 0, 1);
        }
        if (func_10A310() != 0) {
            func_0A7E70(&D_00160510, 1, 1, 1);
        } else {
            func_0A7E70(&D_00160510, 1, 0, 1);
        }
    } else {
        func_0A7E70(&D_00160510, 0, 0, 1);
        func_0A7E70(&D_00160510, 1, 0, 1);
    }
    pad = func_079438(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0C4F98()) {
        case 2:
            func_0C5270(0);
            if (D_00160060 == 2) {
                D_00160060 = 4;
            }
            if (D_00160064 == 1) {
                D_001605B8 = func_10A5E8();
                D_00160060 = 4;
                D_00160064 = 0;
            }
            if (D_00160068 == 1) {
                D_00160068 = 0;
            }
            break;
        case 1:
            if (D_00160064 == 1) {
                D_00160064 = 2;
                func_0C5270(0);
                func_0B7AD0();
            } else if (D_00160060 == 2) {
                func_0C5270(0);
                func_0B7A50();
            } else {
                func_020278();
                func_0C5270(0);
                D_0014E79C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_0016005C = 1;
                func_0B77B8((void (*)(void))func_0B78D8, func_0B7958);
                func_0AAF30(0x26);
            }
            break;
        case 0:
        default:
            func_0B7988();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0A4570(7);
        func_016E40(4, 0);
    } else if (pad & 0x1000) {
        func_0A4570(0);
        func_0A4570(7);
        if (D_001605BC != 0) {
            func_0AAF30(D_001605BC);
            D_001605BC = 0;
        } else {
            func_0AAF30(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00160510.items[D_00160510.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0B5068();
            } else if (action == 1001) {
                func_0B50E0();
            } else if (action == 1002) {
                func_0B7988();
            } else if (action == 1003) {
                func_0B7988();
            } else if (action == 0) {
                func_016E40(4, 0);
            } else {
                func_0A4570(6);
                if (action == 10) {
                    func_0B9888(6);
                }
                func_0AAF30(action);
            }
            func_0A4570(1);
        }
    } else {
        if (D_0016006D != 0 && D_00160064 == 0) {
            func_024648();
            D_0016006D = 0;
        }
        func_0A7B50(&D_00160510, pad);
    }
    D_00160510.result = func_0A1138(D_0015BDB0);
}
