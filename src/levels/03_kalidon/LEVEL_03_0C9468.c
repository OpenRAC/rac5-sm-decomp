/* RAC5 role
 * Symbol: func_0C9468
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C92C0. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_087E78 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00219810 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C9468; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C9468 */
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

extern Menu D_00219810;
extern int D_00219360;
extern int D_00219364;
extern int D_00219368;
extern unsigned char D_0021935C;
extern unsigned char D_0021936D;
extern unsigned char D_00207A9C;
extern int D_002198B8;
extern int D_002198BC;
extern char D_002150B0[];

extern int func_0D7708(void);
extern int func_1311A8(int unused);
extern int func_0B97B0(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_0272E8(int a, int b);
extern int func_131208(void);
extern unsigned int func_087E78(int mask);
extern unsigned int func_0D6850(void);
extern unsigned int func_0D71C0(void);
extern unsigned int func_0D6840(void);
extern void func_0D6B18(int a);
extern void func_0C9408(void);
extern void func_0C9388(void);
extern void func_025368(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C90F0(void (*yes)(void), void (*no)(void));
extern int func_0BC868(int screen);
extern void func_0C92C0(void);
extern int func_1314E0(void);
extern int func_0B9490(Menu *menu, unsigned int pad);
extern void func_029EA8(void);
extern void func_0C69A0(void);
extern void func_0C6A18(void);
extern void func_01A590(int a, int b);
extern int func_0B5E08(int index);
extern void func_0CB128(int a);
extern int func_0B28A0(char *p);
extern int func_0C9210(void);
extern void func_0C9290(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D6850() != 0) {
        if (func_0D71C0() != 0) {
            int t = D_00219360 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C9468(void)
{
    unsigned int pad;

    if (func_0D7708() != 0) {
        return;
    }
    if (func_1311A8(0) != 0) {
        if (func_0272E8(0x92, 0xFF) == 0) {
            func_0B97B0(&D_00219810, 0, 1, 1);
        } else {
            func_0B97B0(&D_00219810, 0, 0, 1);
        }
        if (func_131208() != 0) {
            func_0B97B0(&D_00219810, 1, 1, 1);
        } else {
            func_0B97B0(&D_00219810, 1, 0, 1);
        }
    } else {
        func_0B97B0(&D_00219810, 0, 0, 1);
        func_0B97B0(&D_00219810, 1, 0, 1);
    }
    pad = func_087E78(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D6840()) {
        case 2:
            func_0D6B18(0);
            if (D_00219360 == 2) {
                D_00219360 = 4;
            }
            if (D_00219364 == 1) {
                D_002198B8 = func_1314E0();
                D_00219360 = 4;
                D_00219364 = 0;
            }
            if (D_00219368 == 1) {
                D_00219368 = 0;
            }
            break;
        case 1:
            if (D_00219364 == 1) {
                D_00219364 = 2;
                func_0D6B18(0);
                func_0C9408();
            } else if (D_00219360 == 2) {
                func_0D6B18(0);
                func_0C9388();
            } else {
                func_025368();
                func_0D6B18(0);
                D_00207A9C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_0021935C = 1;
                func_0C90F0((void (*)(void))func_0C9210, func_0C9290);
                func_0BC868(0x26);
            }
            break;
        case 0:
        default:
            func_0C92C0();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B5E08(7);
        func_01A590(4, 0);
    } else if (pad & 0x1000) {
        func_0B5E08(0);
        func_0B5E08(7);
        if (D_002198BC != 0) {
            func_0BC868(D_002198BC);
            D_002198BC = 0;
        } else {
            func_0BC868(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00219810.items[D_00219810.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C69A0();
            } else if (action == 1001) {
                func_0C6A18();
            } else if (action == 1002) {
                func_0C92C0();
            } else if (action == 1003) {
                func_0C92C0();
            } else if (action == 0) {
                func_01A590(4, 0);
            } else {
                func_0B5E08(6);
                if (action == 10) {
                    func_0CB128(6);
                }
                func_0BC868(action);
            }
            func_0B5E08(1);
        }
    } else {
        if (D_0021936D != 0 && D_00219364 == 0) {
            func_029EA8();
            D_0021936D = 0;
        }
        func_0B9490(&D_00219810, pad);
    }
    D_00219810.result = func_0B28A0(D_002150B0);
}
