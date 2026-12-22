/* RAC5 role
 * Symbol: func_0C7C28
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0C7A80. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_085978 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_001F0510 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C7C28; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C7C28 */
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

extern Menu D_001F0510;
extern int D_001F0060;
extern int D_001F0064;
extern int D_001F0068;
extern unsigned char D_001F005C;
extern unsigned char D_001F006D;
extern unsigned char D_001DE79C;
extern int D_001F05B8;
extern int D_001F05BC;
extern char D_001EBDB0[];

extern int func_0D5EC8(void);
extern int func_12E758(int unused);
extern int func_0B7F70(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_026148(int a, int b);
extern int func_12E7B8(void);
extern unsigned int func_085978(int mask);
extern unsigned int func_0D5010(void);
extern unsigned int func_0D5980(void);
extern unsigned int func_0D5000(void);
extern void func_0D52D8(int a);
extern void func_0C7BC8(void);
extern void func_0C7B48(void);
extern void func_024430(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0C78B0(void (*yes)(void), void (*no)(void));
extern int func_0BB028(int screen);
extern void func_0C7A80(void);
extern int func_12EA90(void);
extern int func_0B7C50(Menu *menu, unsigned int pad);
extern void func_028D28(void);
extern void func_0C5160(void);
extern void func_0C51D8(void);
extern void func_019DC0(int a, int b);
extern int func_0B45C8(int index);
extern void func_0C98E8(int a);
extern int func_0B1078(char *p);
extern int func_0C79D0(void);
extern void func_0C7A50(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0D5010() != 0) {
        if (func_0D5980() != 0) {
            int t = D_001F0060 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0C7C28(void)
{
    unsigned int pad;

    if (func_0D5EC8() != 0) {
        return;
    }
    if (func_12E758(0) != 0) {
        if (func_026148(0x92, 0xFF) == 0) {
            func_0B7F70(&D_001F0510, 0, 1, 1);
        } else {
            func_0B7F70(&D_001F0510, 0, 0, 1);
        }
        if (func_12E7B8() != 0) {
            func_0B7F70(&D_001F0510, 1, 1, 1);
        } else {
            func_0B7F70(&D_001F0510, 1, 0, 1);
        }
    } else {
        func_0B7F70(&D_001F0510, 0, 0, 1);
        func_0B7F70(&D_001F0510, 1, 0, 1);
    }
    pad = func_085978(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0D5000()) {
        case 2:
            func_0D52D8(0);
            if (D_001F0060 == 2) {
                D_001F0060 = 4;
            }
            if (D_001F0064 == 1) {
                D_001F05B8 = func_12EA90();
                D_001F0060 = 4;
                D_001F0064 = 0;
            }
            if (D_001F0068 == 1) {
                D_001F0068 = 0;
            }
            break;
        case 1:
            if (D_001F0064 == 1) {
                D_001F0064 = 2;
                func_0D52D8(0);
                func_0C7BC8();
            } else if (D_001F0060 == 2) {
                func_0D52D8(0);
                func_0C7B48();
            } else {
                func_024430();
                func_0D52D8(0);
                D_001DE79C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_001F005C = 1;
                func_0C78B0((void (*)(void))func_0C79D0, func_0C7A50);
                func_0BB028(0x26);
            }
            break;
        case 0:
        default:
            func_0C7A80();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0B45C8(7);
        func_019DC0(4, 0);
    } else if (pad & 0x1000) {
        func_0B45C8(0);
        func_0B45C8(7);
        if (D_001F05BC != 0) {
            func_0BB028(D_001F05BC);
            D_001F05BC = 0;
        } else {
            func_0BB028(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_001F0510.items[D_001F0510.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0C5160();
            } else if (action == 1001) {
                func_0C51D8();
            } else if (action == 1002) {
                func_0C7A80();
            } else if (action == 1003) {
                func_0C7A80();
            } else if (action == 0) {
                func_019DC0(4, 0);
            } else {
                func_0B45C8(6);
                if (action == 10) {
                    func_0C98E8(6);
                }
                func_0BB028(action);
            }
            func_0B45C8(1);
        }
    } else {
        if (D_001F006D != 0 && D_001F0064 == 0) {
            func_028D28();
            D_001F006D = 0;
        }
        func_0B7C50(&D_001F0510, pad);
    }
    D_001F0510.result = func_0B1078(D_001EBDB0);
}
