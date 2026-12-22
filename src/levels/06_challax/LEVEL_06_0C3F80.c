/* RAC5 role
 * Symbol: func_0C3F80
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C3DD8. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_080E98 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_001F0090 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C3F80; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C3F80 */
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

extern Menu D_001F0090;
extern int D_001EFBE0;
extern int D_001EFBE4;
extern int D_001EFBE8;
extern unsigned char D_001EFBDC;
extern unsigned char D_001EFBED;
extern unsigned char D_001DE31C;
extern int D_001F0138;
extern int D_001F013C;
extern char D_001EB930[];

extern int func_0D2220(void);
extern int func_1294B0(int unused);
extern int func_0B42C8(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_0258B8(int a, int b);
extern int func_129510(void);
extern unsigned int func_080E98(int mask);
extern unsigned int func_0D1368(void);
extern unsigned int func_0D1CD8(void);
extern unsigned int func_0D1358(void);
extern void func_0D1630(int a);
extern void func_0C3F20(void);
extern void func_0C3EA0(void);
extern void func_023BA0(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C3C08(void (*yes)(void), void (*no)(void));
extern int func_0B7380(int screen);
extern void func_0C3DD8(void);
extern int func_1297E8(void);
extern int func_0B3FA8(Menu *menu, unsigned int pad);
extern void func_028498(void);
extern void func_0C14B8(void);
extern void func_0C1530(void);
extern void func_019028(int a, int b);
extern int func_0B0848(int index);
extern void func_0C5C40(int a);
extern int func_0AD2F8(char *p);
extern int func_0C3D28(void);
extern void func_0C3DA8(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D1368() != 0) {
        if (func_0D1CD8() != 0) {
            int t = D_001EFBE0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C3F80(void)
{
    unsigned int pad;

    if (func_0D2220() != 0) {
        return;
    }
    if (func_1294B0(0) != 0) {
        if (func_0258B8(0x92, 0xFF) == 0) {
            func_0B42C8(&D_001F0090, 0, 1, 1);
        } else {
            func_0B42C8(&D_001F0090, 0, 0, 1);
        }
        if (func_129510() != 0) {
            func_0B42C8(&D_001F0090, 1, 1, 1);
        } else {
            func_0B42C8(&D_001F0090, 1, 0, 1);
        }
    } else {
        func_0B42C8(&D_001F0090, 0, 0, 1);
        func_0B42C8(&D_001F0090, 1, 0, 1);
    }
    pad = func_080E98(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D1358()) {
        case 2:
            func_0D1630(0);
            if (D_001EFBE0 == 2) {
                D_001EFBE0 = 4;
            }
            if (D_001EFBE4 == 1) {
                D_001F0138 = func_1297E8();
                D_001EFBE0 = 4;
                D_001EFBE4 = 0;
            }
            if (D_001EFBE8 == 1) {
                D_001EFBE8 = 0;
            }
            break;
        case 1:
            if (D_001EFBE4 == 1) {
                D_001EFBE4 = 2;
                func_0D1630(0);
                func_0C3F20();
            } else if (D_001EFBE0 == 2) {
                func_0D1630(0);
                func_0C3EA0();
            } else {
                func_023BA0();
                func_0D1630(0);
                D_001DE31C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_001EFBDC = 1;
                func_0C3C08((void (*)(void))func_0C3D28, func_0C3DA8);
                func_0B7380(0x26);
            }
            break;
        case 0:
        default:
            func_0C3DD8();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B0848(7);
        func_019028(4, 0);
    } else if (pad & 0x1000) {
        func_0B0848(0);
        func_0B0848(7);
        if (D_001F013C != 0) {
            func_0B7380(D_001F013C);
            D_001F013C = 0;
        } else {
            func_0B7380(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_001F0090.items[D_001F0090.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C14B8();
            } else if (action == 1001) {
                func_0C1530();
            } else if (action == 1002) {
                func_0C3DD8();
            } else if (action == 1003) {
                func_0C3DD8();
            } else if (action == 0) {
                func_019028(4, 0);
            } else {
                func_0B0848(6);
                if (action == 10) {
                    func_0C5C40(6);
                }
                func_0B7380(action);
            }
            func_0B0848(1);
        }
    } else {
        if (D_001EFBED != 0 && D_001EFBE4 == 0) {
            func_028498();
            D_001EFBED = 0;
        }
        func_0B3FA8(&D_001F0090, pad);
    }
    D_001F0090.result = func_0AD2F8(D_001EB930);
}
