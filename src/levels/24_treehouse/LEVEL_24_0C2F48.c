/* RAC5 role
 * Symbol: func_0C2F48
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C2DA0. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_0812C0 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_001D1E10 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C2F48; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C2F48 */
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

extern Menu D_001D1E10;
extern int D_001D1960;
extern int D_001D1964;
extern int D_001D1968;
extern unsigned char D_001D195C;
extern unsigned char D_001D196D;
extern unsigned char D_001C009C;
extern int D_001D1EB8;
extern int D_001D1EBC;
extern char D_001CD6B0[];

extern int func_0D1288(void);
extern int func_1288E0(int unused);
extern int func_0B3258(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_024D38(int a, int b);
extern int func_128940(void);
extern unsigned int func_0812C0(int mask);
extern unsigned int func_0D03C0(void);
extern unsigned int func_0D0D30(void);
extern unsigned int func_0D03B0(void);
extern void func_0D0688(int a);
extern void func_0C2EE8(void);
extern void func_0C2E68(void);
extern void func_023218(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C2BD0(void (*yes)(void), void (*no)(void));
extern int func_0B6348(int screen);
extern void func_0C2DA0(void);
extern int func_128C18(void);
extern int func_0B2F38(Menu *menu, unsigned int pad);
extern void func_0275F0(void);
extern void func_0C0480(void);
extern void func_0C04F8(void);
extern void func_018E18(int a, int b);
extern int func_0AF8B0(int index);
extern void func_0C4C88(int a);
extern int func_0AC330(char *p);
extern int func_0C2CF0(void);
extern void func_0C2D70(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D03C0() != 0) {
        if (func_0D0D30() != 0) {
            int t = D_001D1960 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C2F48(void)
{
    unsigned int pad;

    if (func_0D1288() != 0) {
        return;
    }
    if (func_1288E0(0) != 0) {
        if (func_024D38(0x92, 0xFF) == 0) {
            func_0B3258(&D_001D1E10, 0, 1, 1);
        } else {
            func_0B3258(&D_001D1E10, 0, 0, 1);
        }
        if (func_128940() != 0) {
            func_0B3258(&D_001D1E10, 1, 1, 1);
        } else {
            func_0B3258(&D_001D1E10, 1, 0, 1);
        }
    } else {
        func_0B3258(&D_001D1E10, 0, 0, 1);
        func_0B3258(&D_001D1E10, 1, 0, 1);
    }
    pad = func_0812C0(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D03B0()) {
        case 2:
            func_0D0688(0);
            if (D_001D1960 == 2) {
                D_001D1960 = 4;
            }
            if (D_001D1964 == 1) {
                D_001D1EB8 = func_128C18();
                D_001D1960 = 4;
                D_001D1964 = 0;
            }
            if (D_001D1968 == 1) {
                D_001D1968 = 0;
            }
            break;
        case 1:
            if (D_001D1964 == 1) {
                D_001D1964 = 2;
                func_0D0688(0);
                func_0C2EE8();
            } else if (D_001D1960 == 2) {
                func_0D0688(0);
                func_0C2E68();
            } else {
                func_023218();
                func_0D0688(0);
                D_001C009C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_001D195C = 1;
                func_0C2BD0((void (*)(void))func_0C2CF0, func_0C2D70);
                func_0B6348(0x26);
            }
            break;
        case 0:
        default:
            func_0C2DA0();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0AF8B0(7);
        func_018E18(4, 0);
    } else if (pad & 0x1000) {
        func_0AF8B0(0);
        func_0AF8B0(7);
        if (D_001D1EBC != 0) {
            func_0B6348(D_001D1EBC);
            D_001D1EBC = 0;
        } else {
            func_0B6348(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_001D1E10.items[D_001D1E10.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C0480();
            } else if (action == 1001) {
                func_0C04F8();
            } else if (action == 1002) {
                func_0C2DA0();
            } else if (action == 1003) {
                func_0C2DA0();
            } else if (action == 0) {
                func_018E18(4, 0);
            } else {
                func_0AF8B0(6);
                if (action == 10) {
                    func_0C4C88(6);
                }
                func_0B6348(action);
            }
            func_0AF8B0(1);
        }
    } else {
        if (D_001D196D != 0 && D_001D1964 == 0) {
            func_0275F0();
            D_001D196D = 0;
        }
        func_0B2F38(&D_001D1E10, pad);
    }
    D_001D1E10.result = func_0AC330(D_001CD6B0);
}
