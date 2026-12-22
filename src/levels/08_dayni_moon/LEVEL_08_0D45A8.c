/* RAC5 role
 * Symbol: func_0D45A8
 * Name: UpdateMenuFrame
 * Kind: descriptive
 * Subsystem: Menu / Main list
 * Confidence: medium
 * Behavior: Runs one frame of a menu while no other screen is busy. It first
 *   enables or disables entries 0 and 1. While a question box is open it waits
 *   for the answer: answer 2 closes the box and resets the pending states,
 *   answer 1 carries out the pending step or mutes the music and opens the
 *   next box, and any other result goes to func_0D4400. Without a box, pad bit
 *   8 leaves the menu, bit 0x1000 goes back, bit 0x4000 runs the action of the
 *   selected entry and other input moves the selection.
 * Evidence: func_090070 returns the pad buttons for the mask 0x6B10. The
 *   entry list D_0024A050 holds item pointers, the index at +8 and the entry
 *   action at +0xD0 of an item; actions 1000 to 1003 and 0 have their own
 *   branches. SND_SetGlobalMusicVolume is a named library call.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D45A8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D45A8 */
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

extern Menu D_0024A050;
extern int D_00249BA0;
extern int D_00249BA4;
extern int D_00249BA8;
extern unsigned char D_00249B9C;
extern unsigned char D_00249BAD;
extern unsigned char D_00237F9C;
extern int D_0024A0F8;
extern int D_0024A0FC;
extern char D_002458F0[];

extern int func_0E28F0(void);
extern int func_144318(int unused);
extern int func_0C48B8(Menu *menu, unsigned int index, int enabled, int redraw);
extern int func_027A30(int a, int b);
extern int func_144378(void);
extern unsigned int func_090070(int mask);
extern unsigned int func_0E1A28(void);
extern unsigned int func_0E2398(void);
extern unsigned int func_0E1A18(void);
extern void func_0E1CF0(int a);
extern void func_0D4548(void);
extern void func_0D44C8(void);
extern void func_025D18(void);
extern void SND_SetGlobalMusicVolume(float volume) __asm__("SND_SetGlobalMusicVolume__Ff");
extern void func_0D4230(void (*yes)(void), void (*no)(void));
extern int func_0C79A8(int screen);
extern void func_0D4400(void);
extern int func_144650(void);
extern int func_0C4598(Menu *menu, unsigned int pad);
extern void func_02A628(void);
extern void func_0D1AE0(void);
extern void func_0D1B58(void);
extern void func_01B1A0(int a, int b);
extern int func_0C0F10(int index);
extern void func_0D62E8(int a);
extern int func_0BD750(char *p);
extern int func_0D4350(void);
extern void func_0D43D0(void);

static __inline__ long DialogOpen(void)
{
    long ok = 0;

    if (func_0E1A28() != 0) {
        if (func_0E2398() != 0) {
            int t = D_00249BA0 != 1;

            ok = t;
        }
    }
    return ok;
}

void func_0D45A8(void)
{
    unsigned int pad;

    if (func_0E28F0() != 0) {
        return;
    }
    if (func_144318(0) != 0) {
        if (func_027A30(0x92, 0xFF) == 0) {
            func_0C48B8(&D_0024A050, 0, 1, 1);
        } else {
            func_0C48B8(&D_0024A050, 0, 0, 1);
        }
        if (func_144378() != 0) {
            func_0C48B8(&D_0024A050, 1, 1, 1);
        } else {
            func_0C48B8(&D_0024A050, 1, 0, 1);
        }
    } else {
        func_0C48B8(&D_0024A050, 0, 0, 1);
        func_0C48B8(&D_0024A050, 1, 0, 1);
    }
    pad = func_090070(0x6B10);
    if (DialogOpen() & 0xFF) {
        switch (func_0E1A18()) {
        case 2:
            func_0E1CF0(0);
            if (D_00249BA0 == 2) {
                D_00249BA0 = 4;
            }
            if (D_00249BA4 == 1) {
                D_0024A0F8 = func_144650();
                D_00249BA0 = 4;
                D_00249BA4 = 0;
            }
            if (D_00249BA8 == 1) {
                D_00249BA8 = 0;
            }
            break;
        case 1:
            if (D_00249BA4 == 1) {
                D_00249BA4 = 2;
                func_0E1CF0(0);
                func_0D4548();
            } else if (D_00249BA0 == 2) {
                func_0E1CF0(0);
                func_0D44C8();
            } else {
                func_025D18();
                func_0E1CF0(0);
                D_00237F9C = 0;
                SND_SetGlobalMusicVolume(0.0f);
                D_00249B9C = 1;
                func_0D4230((void (*)(void))func_0D4350, func_0D43D0);
                func_0C79A8(0x26);
            }
            break;
        case 0:
        default:
            func_0D4400();
            break;
        }
        return;
    }
    if (pad & 8) {
        func_0C0F10(7);
        func_01B1A0(4, 0);
    } else if (pad & 0x1000) {
        func_0C0F10(0);
        func_0C0F10(7);
        if (D_0024A0FC != 0) {
            func_0C79A8(D_0024A0FC);
            D_0024A0FC = 0;
        } else {
            func_0C79A8(3);
        }
    } else if (pad & 0x4000) {
        Item *item = D_0024A050.items[D_0024A050.index];

        if (item->enabled != 0) {
            int action = item->action;

            if (action == 1000) {
                func_0D1AE0();
            } else if (action == 1001) {
                func_0D1B58();
            } else if (action == 1002) {
                func_0D4400();
            } else if (action == 1003) {
                func_0D4400();
            } else if (action == 0) {
                func_01B1A0(4, 0);
            } else {
                func_0C0F10(6);
                if (action == 10) {
                    func_0D62E8(6);
                }
                func_0C79A8(action);
            }
            func_0C0F10(1);
        }
    } else {
        if (D_00249BAD != 0 && D_00249BA4 == 0) {
            func_02A628();
            D_00249BAD = 0;
        }
        func_0C4598(&D_0024A050, pad);
    }
    D_0024A050.result = func_0BD750(D_002458F0);
}
