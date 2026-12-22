/* RAC5 role
 * Symbol: func_0CAAC0
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0CA918. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_088388 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_0020A190 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CAAC0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CAAC0 */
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

extern Menu D_0020A190;
extern int D_00209CE0;
extern int D_00209CE4;
extern int D_00209CE8;
extern unsigned char D_00209CDC;
extern unsigned char D_00209CED;
extern unsigned char D_001F841C;
extern int D_0020A238;
extern int D_0020A23C;
extern char D_00205A30[];

extern int func_0D8D60(void);
extern int func_130C40(int unused);
extern int func_0BAD10(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_026CE8(int a, int b);
extern int func_130CA0(void);
extern unsigned int func_088388(int mask);
extern unsigned int func_0D7EA8(void);
extern unsigned int func_0D8818(void);
extern unsigned int func_0D7E98(void);
extern void func_0D8170(int a);
extern void func_0CAA60(void);
extern void func_0CA9E0(void);
extern void func_024E00(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0CA748(void (*yes)(void), void (*no)(void));
extern int func_0BDDD0(int screen);
extern void func_0CA918(void);
extern int func_130F78(void);
extern int func_0BA9F0(Menu *menu, unsigned int pad);
extern void func_029E88(void);
extern void func_0C7F30(void);
extern void func_0C7FA8(void);
extern void func_019EA8(int a, int b);
extern int func_0B71F8(int index);
extern void func_0CC780(int a);
extern int func_0B3C90(char *p);
extern int func_0CA868(void);
extern void func_0CA8E8(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D7EA8() != 0) {
        if (func_0D8818() != 0) {
            int t = D_00209CE0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0CAAC0(void)
{
    unsigned int pad;

    if (func_0D8D60() != 0) {
        return;
    }
    if (func_130C40(0) != 0) {
        if (func_026CE8(0x92, 0xFF) == 0) {
            func_0BAD10(&D_0020A190, 0, 1, 1);
        } else {
            func_0BAD10(&D_0020A190, 0, 0, 1);
        }
        if (func_130CA0() != 0) {
            func_0BAD10(&D_0020A190, 1, 1, 1);
        } else {
            func_0BAD10(&D_0020A190, 1, 0, 1);
        }
    } else {
        func_0BAD10(&D_0020A190, 0, 0, 1);
        func_0BAD10(&D_0020A190, 1, 0, 1);
    }
    pad = func_088388(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D7E98()) {
        case 2:
            func_0D8170(0);
            if (D_00209CE0 == 2) {
                D_00209CE0 = 4;
            }
            if (D_00209CE4 == 1) {
                D_0020A238 = func_130F78();
                D_00209CE0 = 4;
                D_00209CE4 = 0;
            }
            if (D_00209CE8 == 1) {
                D_00209CE8 = 0;
            }
            break;
        case 1:
            if (D_00209CE4 == 1) {
                D_00209CE4 = 2;
                func_0D8170(0);
                func_0CAA60();
            } else if (D_00209CE0 == 2) {
                func_0D8170(0);
                func_0CA9E0();
            } else {
                func_024E00();
                func_0D8170(0);
                D_001F841C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_00209CDC = 1;
                func_0CA748((void (*)(void))func_0CA868, func_0CA8E8);
                func_0BDDD0(0x26);
            }
            break;
        case 0:
        default:
            func_0CA918();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B71F8(7);
        func_019EA8(4, 0);
    } else if (pad & 0x1000) {
        func_0B71F8(0);
        func_0B71F8(7);
        if (D_0020A23C != 0) {
            func_0BDDD0(D_0020A23C);
            D_0020A23C = 0;
        } else {
            func_0BDDD0(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_0020A190.items[D_0020A190.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C7F30();
            } else if (action == 1001) {
                func_0C7FA8();
            } else if (action == 1002) {
                func_0CA918();
            } else if (action == 1003) {
                func_0CA918();
            } else if (action == 0) {
                func_019EA8(4, 0);
            } else {
                func_0B71F8(6);
                if (action == 10) {
                    func_0CC780(6);
                }
                func_0BDDD0(action);
            }
            func_0B71F8(1);
        }
    } else {
        if (D_00209CED != 0 && D_00209CE4 == 0) {
            func_029E88();
            D_00209CED = 0;
        }
        func_0BA9F0(&D_0020A190, pad);
    }
    D_0020A190.result = func_0B3C90(D_00205A30);
}
