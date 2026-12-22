/* RAC5 role
 * Symbol: func_0B8008
 * Name: UpdateMenuInput
 * Kind: descriptive
 * Subsystem: Menus / Input
 * Confidence: medium
 * Behavior: Reads the menu button bits once per frame unless a blocking
 *   state is active. While an overlay is up and the mode is not 1, its result
 *   decides whether a pending request is accepted, turned into a confirmation
 *   or cancelled. Otherwise start opens a menu, cancel returns to the previous
 *   screen or a default one, and confirm runs the action of the current item,
 *   with special actions for kinds 0 and 1000 to 1003. Other input goes to the
 *   menu object, which is then updated.
 * Evidence: The mode words are D_001A2360, D_001A2364 and D_001A2368 and the
 *   menu object is D_001A2638. func_0C56A0 and func_0C6010 test the overlay
 *   and func_0C5690 returns its result. The confirm path sets the global music
 *   volume to 0 through the named import; the meaning of each screen number is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B8008; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B8008 */
typedef enum { St0, St1, St2 } St_0B8AC8;

typedef struct Item_0B8AC8 {
    char pad0[0xCC];
    unsigned char active;
    char padCD[3];
    int kind;
} Item_0B8AC8;

typedef struct Ctx_0B8AC8 {
    Item_0B8AC8 **items;
    char pad4[4];
    int cur;
    char padC[0x10];
    int result;
} Ctx_0B8AC8;

extern int D_001A2360;
extern int D_001A2364;
extern int D_001A2368;
extern char D_001A235C;
extern unsigned char D_001A236D;
extern char D_0018E4A4;
extern int D_001A26E0;
extern int D_001A26E4;
extern Ctx_0B8AC8 D_001A2638;
extern char D_0019E0B0[];

extern unsigned int func_0C6558(void);
extern unsigned int func_0AB560(void);
extern unsigned int func_07A078(int first, int second);
extern unsigned int func_0C56A0(void);
extern unsigned int func_0C6010(void);
extern unsigned int func_0C5690(void);
extern void func_0C5968(int a);
extern unsigned int func_10F348(void);
extern void func_0B7FA8(void);
extern void func_0B7F28(void);
extern void func_022A00(void);
extern int func_0B7DB0(void);
extern void func_0B7E30(void);
extern void func_0B7C90(void (*a)(void), void (*b)(void));
extern int func_0AB448(int a);
extern void func_0B7E60(void);
extern int func_0A4590(int a);
extern void func_018518(int a, int b);
extern void func_0B4D68(void);
extern void func_0B4DE0(void);
extern void func_0B9F80(unsigned int value);
extern void func_027488(void);
extern int func_0A7C38(Ctx_0B8AC8 *c, int bits);
extern int func_0A0918(void *p);
extern void SND_SetGlobalMusicVolume(float v) __asm__("SND_SetGlobalMusicVolume__Ff");

static __inline__ long long overlayActive(void)
{
    long long r = 0;
    if (func_0C56A0() && func_0C6010()) {
        int t = D_001A2360 != 1;
        r = t;
    }
    return r;
}

void func_0B8008(void) {
    int bits;
    long long flag;
    St_0B8AC8 st;
    int k;
    Item_0B8AC8 *it;

    if (func_0C6558())
        return;
    bits = func_07A078(0x6B10, func_0AB560());
    flag = overlayActive();
    if (flag & 0xFF) {
        st = func_0C5690();
        switch (st) {
        case 2:
            func_0C5968(0);
            if (D_001A2360 == st)
                D_001A2360 = 4;
            if (D_001A2364 == 1) {
                D_001A26E0 = func_10F348();
                D_001A2360 = 4;
                D_001A2364 = 0;
            }
            if (D_001A2368 == 1)
                D_001A2368 = 0;
            break;
        case 1:
            if (D_001A2364 == 1) {
                D_001A2364 = 2;
                func_0C5968(0);
                func_0B7FA8();
                break;
            }
            if (D_001A2360 == 2) {
                func_0C5968(0);
                func_0B7F28();
                break;
            }
            func_022A00();
            func_0C5968(0);
            D_0018E4A4 = 0;
            SND_SetGlobalMusicVolume(0.0f);
            D_001A235C = st;
            func_0B7C90((void (*)(void))func_0B7DB0, func_0B7E30);
            func_0AB448(0x26);
            break;
        case 0:
        default:
            func_0B7E60();
            break;
        }
        return;
    }
    if (bits & 8) {
        func_0A4590(7);
        func_018518(4, 0);
    } else if (bits & 0x1000) {
        func_0A4590(0);
        func_0A4590(7);
        if (D_001A26E4 != 0) {
            func_0AB448(D_001A26E4);
            D_001A26E4 = 0;
        } else {
            func_0AB448(3);
        }
    } else if (bits & 0x4000) {
        it = D_001A2638.items[D_001A2638.cur];
        if (it->active) {
            k = it->kind;
            if (k == 1000) {
                func_0B4D68();
            } else if (k == 1001) {
                func_0B4DE0();
            } else if (k == 1002 ? 1 : k == 1003) {
                func_0B7E60();
            } else if (k == 0) {
                func_018518(4, 0);
            } else {
                func_0A4590(6);
                if (k == 10)
                    func_0B9F80(6);
                func_0AB448(k);
            }
            func_0A4590(1);
        }
    } else {
        if (D_001A236D) {
            if (D_001A2364 == 0) {
                func_027488();
                D_001A236D = 0;
            }
        }
        func_0A7C38(&D_001A2638, bits);
    }
    D_001A2638.result = func_0A0918(D_0019E0B0);
}
