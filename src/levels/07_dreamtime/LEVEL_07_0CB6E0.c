/* RAC5 role
 * Symbol: func_0CB6E0
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0CB538. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_08A0F0 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00215490 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CB6E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CB6E0 */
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

extern Menu D_00215490;
extern int D_00214FE0;
extern int D_00214FE4;
extern int D_00214FE8;
extern unsigned char D_00214FDC;
extern unsigned char D_00214FED;
extern unsigned char D_0020371C;
extern int D_00215538;
extern int D_0021553C;
extern char D_00210D30[];

extern int func_0D9980(void);
extern int func_135DE0(int unused);
extern int func_0BBA28(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_027768(int a, int b);
extern int func_135E40(void);
extern unsigned int func_08A0F0(int mask);
extern unsigned int func_0D8AC8(void);
extern unsigned int func_0D9438(void);
extern unsigned int func_0D8AB8(void);
extern void func_0D8D90(int a);
extern void func_0CB680(void);
extern void func_0CB600(void);
extern void func_025A60(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0CB368(void (*yes)(void), void (*no)(void));
extern int func_0BEAE0(int screen);
extern void func_0CB538(void);
extern int func_136118(void);
extern int func_0BB708(Menu *menu, unsigned int pad);
extern void func_02A3F0(void);
extern void func_0C8C18(void);
extern void func_0C8C90(void);
extern void func_01AEE8(int a, int b);
extern int func_0B8080(int index);
extern void func_0CD3A0(int a);
extern int func_0B4B18(char *p);
extern int func_0CB488(void);
extern void func_0CB508(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D8AC8() != 0) {
        if (func_0D9438() != 0) {
            int t = D_00214FE0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0CB6E0(void)
{
    unsigned int pad;

    if (func_0D9980() != 0) {
        return;
    }
    if (func_135DE0(0) != 0) {
        if (func_027768(0x92, 0xFF) == 0) {
            func_0BBA28(&D_00215490, 0, 1, 1);
        } else {
            func_0BBA28(&D_00215490, 0, 0, 1);
        }
        if (func_135E40() != 0) {
            func_0BBA28(&D_00215490, 1, 1, 1);
        } else {
            func_0BBA28(&D_00215490, 1, 0, 1);
        }
    } else {
        func_0BBA28(&D_00215490, 0, 0, 1);
        func_0BBA28(&D_00215490, 1, 0, 1);
    }
    pad = func_08A0F0(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D8AB8()) {
        case 2:
            func_0D8D90(0);
            if (D_00214FE0 == 2) {
                D_00214FE0 = 4;
            }
            if (D_00214FE4 == 1) {
                D_00215538 = func_136118();
                D_00214FE0 = 4;
                D_00214FE4 = 0;
            }
            if (D_00214FE8 == 1) {
                D_00214FE8 = 0;
            }
            break;
        case 1:
            if (D_00214FE4 == 1) {
                D_00214FE4 = 2;
                func_0D8D90(0);
                func_0CB680();
            } else if (D_00214FE0 == 2) {
                func_0D8D90(0);
                func_0CB600();
            } else {
                func_025A60();
                func_0D8D90(0);
                D_0020371C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_00214FDC = 1;
                func_0CB368((void (*)(void))func_0CB488, func_0CB508);
                func_0BEAE0(0x26);
            }
            break;
        case 0:
        default:
            func_0CB538();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B8080(7);
        func_01AEE8(4, 0);
    } else if (pad & 0x1000) {
        func_0B8080(0);
        func_0B8080(7);
        if (D_0021553C != 0) {
            func_0BEAE0(D_0021553C);
            D_0021553C = 0;
        } else {
            func_0BEAE0(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00215490.items[D_00215490.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C8C18();
            } else if (action == 1001) {
                func_0C8C90();
            } else if (action == 1002) {
                func_0CB538();
            } else if (action == 1003) {
                func_0CB538();
            } else if (action == 0) {
                func_01AEE8(4, 0);
            } else {
                func_0B8080(6);
                if (action == 10) {
                    func_0CD3A0(6);
                }
                func_0BEAE0(action);
            }
            func_0B8080(1);
        }
    } else {
        if (D_00214FED != 0 && D_00214FE4 == 0) {
            func_02A3F0();
            D_00214FED = 0;
        }
        func_0BB708(&D_00215490, pad);
    }
    D_00215490.result = func_0B4B18(D_00210D30);
}
