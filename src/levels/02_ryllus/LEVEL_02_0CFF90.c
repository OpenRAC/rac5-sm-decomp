/* RAC5 role
 * Symbol: func_0CFF90
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0CFDE8. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_08E950 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00216150 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CFF90; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CFF90 */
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

extern Menu D_00216150;
extern int D_00215CA0;
extern int D_00215CA4;
extern int D_00215CA8;
extern unsigned char D_00215C9C;
extern unsigned char D_00215CAD;
extern unsigned char D_0020409C;
extern int D_002161F8;
extern int D_002161FC;
extern char D_002119F0[];

extern int func_0DE2B0(void);
extern int func_139190(int unused);
extern int func_0C02D8(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_027BF0(int a, int b);
extern int func_1391F0(void);
extern unsigned int func_08E950(int mask);
extern unsigned int func_0DD3F8(void);
extern unsigned int func_0DDD68(void);
extern unsigned int func_0DD3E8(void);
extern void func_0DD6C0(int a);
extern void func_0CFF30(void);
extern void func_0CFEB0(void);
extern void func_025DF8(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0CFC18(void (*yes)(void), void (*no)(void));
extern int func_0C3390(int screen);
extern void func_0CFDE8(void);
extern int func_1394C8(void);
extern int func_0BFFB8(Menu *menu, unsigned int pad);
extern void func_02A878(void);
extern void func_0CD4C8(void);
extern void func_0CD540(void);
extern void func_01B188(int a, int b);
extern int func_0BC930(int index);
extern void func_0D1CD0(int a);
extern int func_0B93C8(char *p);
extern int func_0CFD38(void);
extern void func_0CFDB8(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0DD3F8() != 0) {
        if (func_0DDD68() != 0) {
            int t = D_00215CA0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0CFF90(void)
{
    unsigned int pad;

    if (func_0DE2B0() != 0) {
        return;
    }
    if (func_139190(0) != 0) {
        if (func_027BF0(0x92, 0xFF) == 0) {
            func_0C02D8(&D_00216150, 0, 1, 1);
        } else {
            func_0C02D8(&D_00216150, 0, 0, 1);
        }
        if (func_1391F0() != 0) {
            func_0C02D8(&D_00216150, 1, 1, 1);
        } else {
            func_0C02D8(&D_00216150, 1, 0, 1);
        }
    } else {
        func_0C02D8(&D_00216150, 0, 0, 1);
        func_0C02D8(&D_00216150, 1, 0, 1);
    }
    pad = func_08E950(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0DD3E8()) {
        case 2:
            func_0DD6C0(0);
            if (D_00215CA0 == 2) {
                D_00215CA0 = 4;
            }
            if (D_00215CA4 == 1) {
                D_002161F8 = func_1394C8();
                D_00215CA0 = 4;
                D_00215CA4 = 0;
            }
            if (D_00215CA8 == 1) {
                D_00215CA8 = 0;
            }
            break;
        case 1:
            if (D_00215CA4 == 1) {
                D_00215CA4 = 2;
                func_0DD6C0(0);
                func_0CFF30();
            } else if (D_00215CA0 == 2) {
                func_0DD6C0(0);
                func_0CFEB0();
            } else {
                func_025DF8();
                func_0DD6C0(0);
                D_0020409C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_00215C9C = 1;
                func_0CFC18((void (*)(void))func_0CFD38, func_0CFDB8);
                func_0C3390(0x26);
            }
            break;
        case 0:
        default:
            func_0CFDE8();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0BC930(7);
        func_01B188(4, 0);
    } else if (pad & 0x1000) {
        func_0BC930(0);
        func_0BC930(7);
        if (D_002161FC != 0) {
            func_0C3390(D_002161FC);
            D_002161FC = 0;
        } else {
            func_0C3390(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00216150.items[D_00216150.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0CD4C8();
            } else if (action == 1001) {
                func_0CD540();
            } else if (action == 1002) {
                func_0CFDE8();
            } else if (action == 1003) {
                func_0CFDE8();
            } else if (action == 0) {
                func_01B188(4, 0);
            } else {
                func_0BC930(6);
                if (action == 10) {
                    func_0D1CD0(6);
                }
                func_0C3390(action);
            }
            func_0BC930(1);
        }
    } else {
        if (D_00215CAD != 0 && D_00215CA4 == 0) {
            func_02A878();
            D_00215CAD = 0;
        }
        func_0BFFB8(&D_00216150, pad);
    }
    D_00216150.result = func_0B93C8(D_002119F0);
}
