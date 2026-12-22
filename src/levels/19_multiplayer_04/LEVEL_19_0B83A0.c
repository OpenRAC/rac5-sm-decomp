/* RAC5 role
 * Symbol: func_0B83A0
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
 * Evidence: The mode words are D_001AFEE0, D_001AFEE4 and D_001AFEE8 and the
 *   menu object is D_001B01B8. func_0C5A38 and func_0C63A8 test the overlay
 *   and func_0C5A28 returns its result. The confirm path sets the global music
 *   volume to 0 through the named import; the meaning of each screen number is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B83A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B83A0 */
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

extern int D_001AFEE0;
extern int D_001AFEE4;
extern int D_001AFEE8;
extern char D_001AFEDC;
extern unsigned char D_001AFEED;
extern char D_0019C024;
extern int D_001B0260;
extern int D_001B0264;
extern Ctx_0B8AC8 D_001B01B8;
extern char D_001ABC30[];

extern unsigned int func_0C68F0(void);
extern unsigned int func_0AB8F8(void);
extern unsigned int func_079AE8(int first, int second);
extern unsigned int func_0C5A38(void);
extern unsigned int func_0C63A8(void);
extern unsigned int func_0C5A28(void);
extern void func_0C5D00(int a);
extern unsigned int func_110470(void);
extern void func_0B8340(void);
extern void func_0B82C0(void);
extern void func_022CC0(void);
extern int func_0B8148(void);
extern void func_0B81C8(void);
extern void func_0B8028(void (*a)(void), void (*b)(void));
extern int func_0AB7E0(int a);
extern void func_0B81F8(void);
extern int func_0A4928(int a);
extern void func_018898(int a, int b);
extern void func_0B5100(void);
extern void func_0B5178(void);
extern void func_0BA318(unsigned int value);
extern void func_0276B0(void);
extern int func_0A7FD0(Ctx_0B8AC8 *c, int bits);
extern int func_0A0CB0(void *p);
extern void SND_SetGlobalMusicVolume(float v) __asm__("SND_SetGlobalMusicVolume__Ff");

static __inline__ long long overlayActive(void)
{
    long long r = 0;
    if (func_0C5A38() && func_0C63A8()) {
        int t = D_001AFEE0 != 1;
        r = t;
    }
    return r;
}

void func_0B83A0(void) {
    int bits;
    long long flag;
    St_0B8AC8 st;
    int k;
    Item_0B8AC8 *it;

    if (func_0C68F0())
        return;
    bits = func_079AE8(0x6B10, func_0AB8F8());
    flag = overlayActive();
    if (flag & 0xFF) {
        st = func_0C5A28();
        switch (st) {
        case 2:
            func_0C5D00(0);
            if (D_001AFEE0 == st)
                D_001AFEE0 = 4;
            if (D_001AFEE4 == 1) {
                D_001B0260 = func_110470();
                D_001AFEE0 = 4;
                D_001AFEE4 = 0;
            }
            if (D_001AFEE8 == 1)
                D_001AFEE8 = 0;
            break;
        case 1:
            if (D_001AFEE4 == 1) {
                D_001AFEE4 = 2;
                func_0C5D00(0);
                func_0B8340();
                break;
            }
            if (D_001AFEE0 == 2) {
                func_0C5D00(0);
                func_0B82C0();
                break;
            }
            func_022CC0();
            func_0C5D00(0);
            D_0019C024 = 0;
            SND_SetGlobalMusicVolume(0.0f);
            D_001AFEDC = st;
            func_0B8028((void (*)(void))func_0B8148, func_0B81C8);
            func_0AB7E0(0x26);
            break;
        case 0:
        default:
            func_0B81F8();
            break;
        }
        return;
    }
    if (bits & 8) {
        func_0A4928(7);
        func_018898(4, 0);
    } else if (bits & 0x1000) {
        func_0A4928(0);
        func_0A4928(7);
        if (D_001B0264 != 0) {
            func_0AB7E0(D_001B0264);
            D_001B0264 = 0;
        } else {
            func_0AB7E0(3);
        }
    } else if (bits & 0x4000) {
        it = D_001B01B8.items[D_001B01B8.cur];
        if (it->active) {
            k = it->kind;
            if (k == 1000) {
                func_0B5100();
            } else if (k == 1001) {
                func_0B5178();
            } else if (k == 1002 ? 1 : k == 1003) {
                func_0B81F8();
            } else if (k == 0) {
                func_018898(4, 0);
            } else {
                func_0A4928(6);
                if (k == 10)
                    func_0BA318(6);
                func_0AB7E0(k);
            }
            func_0A4928(1);
        }
    } else {
        if (D_001AFEED) {
            if (D_001AFEE4 == 0) {
                func_0276B0();
                D_001AFEED = 0;
            }
        }
        func_0A7FD0(&D_001B01B8, bits);
    }
    D_001B01B8.result = func_0A0CB0(D_001ABC30);
}
