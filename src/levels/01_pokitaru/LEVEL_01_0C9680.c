/* RAC5 role
 * Symbol: func_0C9680
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C94D8. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_088020 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00201190 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C9680; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C9680 */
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

extern Menu D_00201190;
extern int D_00200CE0;
extern int D_00200CE4;
extern int D_00200CE8;
extern unsigned char D_00200CDC;
extern unsigned char D_00200CED;
extern unsigned char D_001EF41C;
extern int D_00201238;
extern int D_0020123C;
extern char D_001FCA30[];

extern int func_0D7920(void);
extern int func_132DE0(int unused);
extern int func_0B99C8(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_027408(int a, int b);
extern int func_132E40(void);
extern unsigned int func_088020(int mask);
extern unsigned int func_0D6A68(void);
extern unsigned int func_0D73D8(void);
extern unsigned int func_0D6A58(void);
extern void func_0D6D30(int a);
extern void func_0C9620(void);
extern void func_0C95A0(void);
extern void func_025498(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C9308(void (*yes)(void), void (*no)(void));
extern int func_0BCA80(int screen);
extern void func_0C94D8(void);
extern int func_133118(void);
extern int func_0B96A8(Menu *menu, unsigned int pad);
extern void func_02A0B0(void);
extern void func_0C6BB8(void);
extern void func_0C6C30(void);
extern void func_01A828(int a, int b);
extern int func_0B6020(int index);
extern void func_0CB340(int a);
extern int func_0B2AB8(char *p);
extern int func_0C9428(void);
extern void func_0C94A8(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D6A68() != 0) {
        if (func_0D73D8() != 0) {
            int t = D_00200CE0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C9680(void)
{
    unsigned int pad;

    if (func_0D7920() != 0) {
        return;
    }
    if (func_132DE0(0) != 0) {
        if (func_027408(0x92, 0xFF) == 0) {
            func_0B99C8(&D_00201190, 0, 1, 1);
        } else {
            func_0B99C8(&D_00201190, 0, 0, 1);
        }
        if (func_132E40() != 0) {
            func_0B99C8(&D_00201190, 1, 1, 1);
        } else {
            func_0B99C8(&D_00201190, 1, 0, 1);
        }
    } else {
        func_0B99C8(&D_00201190, 0, 0, 1);
        func_0B99C8(&D_00201190, 1, 0, 1);
    }
    pad = func_088020(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D6A58()) {
        case 2:
            func_0D6D30(0);
            if (D_00200CE0 == 2) {
                D_00200CE0 = 4;
            }
            if (D_00200CE4 == 1) {
                D_00201238 = func_133118();
                D_00200CE0 = 4;
                D_00200CE4 = 0;
            }
            if (D_00200CE8 == 1) {
                D_00200CE8 = 0;
            }
            break;
        case 1:
            if (D_00200CE4 == 1) {
                D_00200CE4 = 2;
                func_0D6D30(0);
                func_0C9620();
            } else if (D_00200CE0 == 2) {
                func_0D6D30(0);
                func_0C95A0();
            } else {
                func_025498();
                func_0D6D30(0);
                D_001EF41C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_00200CDC = 1;
                func_0C9308((void (*)(void))func_0C9428, func_0C94A8);
                func_0BCA80(0x26);
            }
            break;
        case 0:
        default:
            func_0C94D8();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B6020(7);
        func_01A828(4, 0);
    } else if (pad & 0x1000) {
        func_0B6020(0);
        func_0B6020(7);
        if (D_0020123C != 0) {
            func_0BCA80(D_0020123C);
            D_0020123C = 0;
        } else {
            func_0BCA80(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00201190.items[D_00201190.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C6BB8();
            } else if (action == 1001) {
                func_0C6C30();
            } else if (action == 1002) {
                func_0C94D8();
            } else if (action == 1003) {
                func_0C94D8();
            } else if (action == 0) {
                func_01A828(4, 0);
            } else {
                func_0B6020(6);
                if (action == 10) {
                    func_0CB340(6);
                }
                func_0BCA80(action);
            }
            func_0B6020(1);
        }
    } else {
        if (D_00200CED != 0 && D_00200CE4 == 0) {
            func_02A0B0();
            D_00200CED = 0;
        }
        func_0B96A8(&D_00201190, pad);
    }
    D_00201190.result = func_0B2AB8(D_001FCA30);
}
