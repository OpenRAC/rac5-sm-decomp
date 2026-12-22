/* RAC5 role
 * Symbol: func_0C6930
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C6788. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_0849D8 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_001EAF90 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C6930; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C6930 */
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

extern Menu D_001EAF90;
extern int D_001EAAE0;
extern int D_001EAAE4;
extern int D_001EAAE8;
extern unsigned char D_001EAADC;
extern unsigned char D_001EAAED;
extern unsigned char D_001D921C;
extern int D_001EB038;
extern int D_001EB03C;
extern char D_001E6830[];

extern int func_0D4BD0(void);
extern int func_12BD78(int unused);
extern int func_0B6C78(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_026410(int a, int b);
extern int func_12BDD8(void);
extern unsigned int func_0849D8(int mask);
extern unsigned int func_0D3D18(void);
extern unsigned int func_0D4688(void);
extern unsigned int func_0D3D08(void);
extern void func_0D3FE0(int a);
extern void func_0C68D0(void);
extern void func_0C6850(void);
extern void func_024790(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C65B8(void (*yes)(void), void (*no)(void));
extern int func_0B9D30(int screen);
extern void func_0C6788(void);
extern int func_12C0B0(void);
extern int func_0B6958(Menu *menu, unsigned int pad);
extern void func_028F18(void);
extern void func_0C3E68(void);
extern void func_0C3EE0(void);
extern void func_019C18(int a, int b);
extern int func_0B32D0(int index);
extern void func_0C85F0(int a);
extern int func_0AFD68(char *p);
extern int func_0C66D8(void);
extern void func_0C6758(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D3D18() != 0) {
        if (func_0D4688() != 0) {
            int t = D_001EAAE0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C6930(void)
{
    unsigned int pad;

    if (func_0D4BD0() != 0) {
        return;
    }
    if (func_12BD78(0) != 0) {
        if (func_026410(0x92, 0xFF) == 0) {
            func_0B6C78(&D_001EAF90, 0, 1, 1);
        } else {
            func_0B6C78(&D_001EAF90, 0, 0, 1);
        }
        if (func_12BDD8() != 0) {
            func_0B6C78(&D_001EAF90, 1, 1, 1);
        } else {
            func_0B6C78(&D_001EAF90, 1, 0, 1);
        }
    } else {
        func_0B6C78(&D_001EAF90, 0, 0, 1);
        func_0B6C78(&D_001EAF90, 1, 0, 1);
    }
    pad = func_0849D8(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D3D08()) {
        case 2:
            func_0D3FE0(0);
            if (D_001EAAE0 == 2) {
                D_001EAAE0 = 4;
            }
            if (D_001EAAE4 == 1) {
                D_001EB038 = func_12C0B0();
                D_001EAAE0 = 4;
                D_001EAAE4 = 0;
            }
            if (D_001EAAE8 == 1) {
                D_001EAAE8 = 0;
            }
            break;
        case 1:
            if (D_001EAAE4 == 1) {
                D_001EAAE4 = 2;
                func_0D3FE0(0);
                func_0C68D0();
            } else if (D_001EAAE0 == 2) {
                func_0D3FE0(0);
                func_0C6850();
            } else {
                func_024790();
                func_0D3FE0(0);
                D_001D921C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_001EAADC = 1;
                func_0C65B8((void (*)(void))func_0C66D8, func_0C6758);
                func_0B9D30(0x26);
            }
            break;
        case 0:
        default:
            func_0C6788();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B32D0(7);
        func_019C18(4, 0);
    } else if (pad & 0x1000) {
        func_0B32D0(0);
        func_0B32D0(7);
        if (D_001EB03C != 0) {
            func_0B9D30(D_001EB03C);
            D_001EB03C = 0;
        } else {
            func_0B9D30(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_001EAF90.items[D_001EAF90.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C3E68();
            } else if (action == 1001) {
                func_0C3EE0();
            } else if (action == 1002) {
                func_0C6788();
            } else if (action == 1003) {
                func_0C6788();
            } else if (action == 0) {
                func_019C18(4, 0);
            } else {
                func_0B32D0(6);
                if (action == 10) {
                    func_0C85F0(6);
                }
                func_0B9D30(action);
            }
            func_0B32D0(1);
        }
    } else {
        if (D_001EAAED != 0 && D_001EAAE4 == 0) {
            func_028F18();
            D_001EAAED = 0;
        }
        func_0B6958(&D_001EAF90, pad);
    }
    D_001EAF90.result = func_0AFD68(D_001E6830);
}
