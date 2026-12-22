/* RAC5 role
 * Symbol: func_0B7AA0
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
 * Evidence: The mode words are D_001B01E0, D_001B01E4 and D_001B01E8 and the
 *   menu object is D_001B04B8. func_0C5138 and func_0C5AA8 test the overlay
 *   and func_0C5128 returns its result. The confirm path sets the global music
 *   volume to 0 through the named import; the meaning of each screen number is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B7AA0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B7AA0 */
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

extern int D_001B01E0;
extern int D_001B01E4;
extern int D_001B01E8;
extern char D_001B01DC;
extern unsigned char D_001B01ED;
extern char D_0019C324;
extern int D_001B0560;
extern int D_001B0564;
extern Ctx_0B8AC8 D_001B04B8;
extern char D_001ABF30[];

extern unsigned int func_0C5FF0(void);
extern unsigned int func_0AAFF8(void);
extern unsigned int func_078F80(int first, int second);
extern unsigned int func_0C5138(void);
extern unsigned int func_0C5AA8(void);
extern unsigned int func_0C5128(void);
extern void func_0C5400(int a);
extern unsigned int func_10EA80(void);
extern void func_0B7A40(void);
extern void func_0B79C0(void);
extern void func_0226C8(void);
extern int func_0B7848(void);
extern void func_0B78C8(void);
extern void func_0B7728(void (*a)(void), void (*b)(void));
extern int func_0AAEE0(int a);
extern void func_0B78F8(void);
extern int func_0A40A8(int a);
extern void func_0181E0(int a, int b);
extern void func_0B4800(void);
extern void func_0B4878(void);
extern void func_0B9A18(unsigned int value);
extern void func_0270B8(void);
extern int func_0A76D0(Ctx_0B8AC8 *c, int bits);
extern int func_0A0430(void *p);
extern void SND_SetGlobalMusicVolume(float v) __asm__("SND_SetGlobalMusicVolume__Ff");

static __inline__ long long overlayActive(void)
{
    long long r = 0;
    if (func_0C5138() && func_0C5AA8()) {
        int t = D_001B01E0 != 1;
        r = t;
    }
    return r;
}

void func_0B7AA0(void) {
    int bits;
    long long flag;
    St_0B8AC8 st;
    int k;
    Item_0B8AC8 *it;

    if (func_0C5FF0())
        return;
    bits = func_078F80(0x6B10, func_0AAFF8());
    flag = overlayActive();
    if (flag & 0xFF) {
        st = func_0C5128();
        switch (st) {
        case 2:
            func_0C5400(0);
            if (D_001B01E0 == st)
                D_001B01E0 = 4;
            if (D_001B01E4 == 1) {
                D_001B0560 = func_10EA80();
                D_001B01E0 = 4;
                D_001B01E4 = 0;
            }
            if (D_001B01E8 == 1)
                D_001B01E8 = 0;
            break;
        case 1:
            if (D_001B01E4 == 1) {
                D_001B01E4 = 2;
                func_0C5400(0);
                func_0B7A40();
                break;
            }
            if (D_001B01E0 == 2) {
                func_0C5400(0);
                func_0B79C0();
                break;
            }
            func_0226C8();
            func_0C5400(0);
            D_0019C324 = 0;
            SND_SetGlobalMusicVolume(0.0f);
            D_001B01DC = st;
            func_0B7728((void (*)(void))func_0B7848, func_0B78C8);
            func_0AAEE0(0x26);
            break;
        case 0:
        default:
            func_0B78F8();
            break;
        }
        return;
    }
    if (bits & 8) {
        func_0A40A8(7);
        func_0181E0(4, 0);
    } else if (bits & 0x1000) {
        func_0A40A8(0);
        func_0A40A8(7);
        if (D_001B0564 != 0) {
            func_0AAEE0(D_001B0564);
            D_001B0564 = 0;
        } else {
            func_0AAEE0(3);
        }
    } else if (bits & 0x4000) {
        it = D_001B04B8.items[D_001B04B8.cur];
        if (it->active) {
            k = it->kind;
            if (k == 1000) {
                func_0B4800();
            } else if (k == 1001) {
                func_0B4878();
            } else if (k == 1002 ? 1 : k == 1003) {
                func_0B78F8();
            } else if (k == 0) {
                func_0181E0(4, 0);
            } else {
                func_0A40A8(6);
                if (k == 10)
                    func_0B9A18(6);
                func_0AAEE0(k);
            }
            func_0A40A8(1);
        }
    } else {
        if (D_001B01ED) {
            if (D_001B01E4 == 0) {
                func_0270B8();
                D_001B01ED = 0;
            }
        }
        func_0A76D0(&D_001B04B8, bits);
    }
    D_001B04B8.result = func_0A0430(D_001ABF30);
}
