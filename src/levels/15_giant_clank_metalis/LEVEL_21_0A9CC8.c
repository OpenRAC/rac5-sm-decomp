/* RAC5 role
 * Symbol: func_0A9CC8
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0A9B20. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_06C700 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_00155E10 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A9CC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A9CC8 */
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

extern Menu D_00155E10;
extern int D_00155960;
extern int D_00155964;
extern int D_00155968;
extern unsigned char D_0015595C;
extern unsigned char D_0015596D;
extern unsigned char D_00144084;
extern int D_00155EB8;
extern int D_00155EBC;
extern char D_001516B0[];

extern int func_0B7F60(void);
extern int func_0F1CA8(int unused);
extern int func_09A010(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_0213F8(int a, int b);
extern int func_0F1D08(void);
extern unsigned int func_06C700(int mask);
extern unsigned int func_0B70A8(void);
extern unsigned int func_0B7A18(void);
extern unsigned int func_0B7098(void);
extern void func_0B7370(int a);
extern void func_0A9C68(void);
extern void func_0A9BE8(void);
extern void func_01F7A8(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0A9950(void (*yes)(void), void (*no)(void));
extern int func_09D0C8(int screen);
extern void func_0A9B20(void);
extern int func_0F1FE0(void);
extern int func_099CF0(Menu *menu, unsigned int pad);
extern void func_023888(void);
extern void func_0A7200(void);
extern void func_0A7278(void);
extern void func_016A10(int a, int b);
extern int func_096530(int index);
extern void func_0AB988(int a);
extern int func_093380(char *p);
extern int func_0A9A70(void);
extern void func_0A9AF0(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0B70A8() != 0) {
        if (func_0B7A18() != 0) {
            int t = D_00155960 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0A9CC8(void)
{
    unsigned int pad;

    if (func_0B7F60() != 0) {
        return;
    }
    if (func_0F1CA8(0) != 0) {
        if (func_0213F8(0x92, 0xFF) == 0) {
            func_09A010(&D_00155E10, 0, 1, 1);
        } else {
            func_09A010(&D_00155E10, 0, 0, 1);
        }
        if (func_0F1D08() != 0) {
            func_09A010(&D_00155E10, 1, 1, 1);
        } else {
            func_09A010(&D_00155E10, 1, 0, 1);
        }
    } else {
        func_09A010(&D_00155E10, 0, 0, 1);
        func_09A010(&D_00155E10, 1, 0, 1);
    }
    pad = func_06C700(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0B7098()) {
        case 2:
            func_0B7370(0);
            if (D_00155960 == 2) {
                D_00155960 = 4;
            }
            if (D_00155964 == 1) {
                D_00155EB8 = func_0F1FE0();
                D_00155960 = 4;
                D_00155964 = 0;
            }
            if (D_00155968 == 1) {
                D_00155968 = 0;
            }
            break;
        case 1:
            if (D_00155964 == 1) {
                D_00155964 = 2;
                func_0B7370(0);
                func_0A9C68();
            } else if (D_00155960 == 2) {
                func_0B7370(0);
                func_0A9BE8();
            } else {
                func_01F7A8();
                func_0B7370(0);
                D_00144084 = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_0015595C = 1;
                func_0A9950((void (*)(void))func_0A9A70, func_0A9AF0);
                func_09D0C8(0x26);
            }
            break;
        case 0:
        default:
            func_0A9B20();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_096530(7);
        func_016A10(4, 0);
    } else if (pad & 0x1000) {
        func_096530(0);
        func_096530(7);
        if (D_00155EBC != 0) {
            func_09D0C8(D_00155EBC);
            D_00155EBC = 0;
        } else {
            func_09D0C8(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_00155E10.items[D_00155E10.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0A7200();
            } else if (action == 1001) {
                func_0A7278();
            } else if (action == 1002) {
                func_0A9B20();
            } else if (action == 1003) {
                func_0A9B20();
            } else if (action == 0) {
                func_016A10(4, 0);
            } else {
                func_096530(6);
                if (action == 10) {
                    func_0AB988(6);
                }
                func_09D0C8(action);
            }
            func_096530(1);
        }
    } else {
        if (D_0015596D != 0 && D_00155964 == 0) {
            func_023888();
            D_0015596D = 0;
        }
        func_099CF0(&D_00155E10, pad);
    }
    D_00155E10.result = func_093380(D_001516B0);
}
