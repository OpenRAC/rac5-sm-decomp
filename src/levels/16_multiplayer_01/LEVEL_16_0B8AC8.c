/* RAC5 role
 * Symbol: func_0B8AC8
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
 * Evidence: The mode words are D_001AED60, D_001AED64 and D_001AED68 and the
 *   menu object is D_001AF038. func_0C6160 and func_0C6AD0 test the overlay
 *   and func_0C6150 returns its result. The confirm path sets the global music
 *   volume to 0 through the named import; the meaning of each screen number is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B8AC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B8AC8 */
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

extern int D_001AED60;
extern int D_001AED64;
extern int D_001AED68;
extern char D_001AED5C;
extern unsigned char D_001AED6D;
extern char D_0019AEA4;
extern int D_001AF0E0;
extern int D_001AF0E4;
extern Ctx_0B8AC8 D_001AF038;
extern char D_001AAAB0[];

extern unsigned int func_0C7018(void);
extern unsigned int func_0AC020(void);
extern unsigned int func_079600(int first, int second);
extern unsigned int func_0C6160(void);
extern unsigned int func_0C6AD0(void);
extern unsigned int func_0C6150(void);
extern void func_0C6428(int a);
extern unsigned int func_10FDD0(void);
extern void func_0B8A68(void);
extern void func_0B89E8(void);
extern void func_023080(void);
extern int func_0B8870(void);
extern void func_0B88F0(void);
extern void func_0B8750(void (*a)(void), void (*b)(void));
extern int func_0ABF08(int a);
extern void func_0B8920(void);
extern int func_0A50B0(int a);
extern void func_018B98(int a, int b);
extern void func_0B5828(void);
extern void func_0B58A0(void);
extern void func_0BAA40(unsigned int value);
extern void func_027B08(void);
extern int func_0A86F8(Ctx_0B8AC8 *c, int bits);
extern int func_0A1420(void *p);
extern void SND_SetGlobalMusicVolume(float v) __asm__("SND_SetGlobalMusicVolume__Ff");

static __inline__ long long overlayActive(void)
{
    long long r = 0;
    if (func_0C6160() && func_0C6AD0()) {
        int t = D_001AED60 != 1;
        r = t;
    }
    return r;
}

void func_0B8AC8(void) {
    int bits;
    long long flag;
    St_0B8AC8 st;
    int k;
    Item_0B8AC8 *it;

    if (func_0C7018())
        return;
    bits = func_079600(0x6B10, func_0AC020());
    flag = overlayActive();
    if (flag & 0xFF) {
        st = func_0C6150();
        switch (st) {
        case 2:
            func_0C6428(0);
            if (D_001AED60 == st)
                D_001AED60 = 4;
            if (D_001AED64 == 1) {
                D_001AF0E0 = func_10FDD0();
                D_001AED60 = 4;
                D_001AED64 = 0;
            }
            if (D_001AED68 == 1)
                D_001AED68 = 0;
            break;
        case 1:
            if (D_001AED64 == 1) {
                D_001AED64 = 2;
                func_0C6428(0);
                func_0B8A68();
                break;
            }
            if (D_001AED60 == 2) {
                func_0C6428(0);
                func_0B89E8();
                break;
            }
            func_023080();
            func_0C6428(0);
            D_0019AEA4 = 0;
            SND_SetGlobalMusicVolume(0.0f);
            D_001AED5C = st;
            func_0B8750((void (*)(void))func_0B8870, func_0B88F0);
            func_0ABF08(0x26);
            break;
        case 0:
        default:
            func_0B8920();
            break;
        }
        return;
    }
    if (bits & 8) {
        func_0A50B0(7);
        func_018B98(4, 0);
    } else if (bits & 0x1000) {
        func_0A50B0(0);
        func_0A50B0(7);
        if (D_001AF0E4 != 0) {
            func_0ABF08(D_001AF0E4);
            D_001AF0E4 = 0;
        } else {
            func_0ABF08(3);
        }
    } else if (bits & 0x4000) {
        it = D_001AF038.items[D_001AF038.cur];
        if (it->active) {
            k = it->kind;
            if (k == 1000) {
                func_0B5828();
            } else if (k == 1001) {
                func_0B58A0();
            } else if (k == 1002 ? 1 : k == 1003) {
                func_0B8920();
            } else if (k == 0) {
                func_018B98(4, 0);
            } else {
                func_0A50B0(6);
                if (k == 10)
                    func_0BAA40(6);
                func_0ABF08(k);
            }
            func_0A50B0(1);
        }
    } else {
        if (D_001AED6D) {
            if (D_001AED64 == 0) {
                func_027B08();
                D_001AED6D = 0;
            }
        }
        func_0A86F8(&D_001AF038, bits);
    }
    D_001AF038.result = func_0A1420(D_001AAAB0);
}
