/* RAC5 role
 * Symbol: func_0A2FF8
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
 * Evidence: The mode words are D_00111440, D_00111444 and D_00111448 and the
 *   menu object is D_00111718. func_0B0690 and func_0B1000 test the overlay
 *   and func_0B0680 returns its result. The confirm path sets the global music
 *   volume to 0 through the named import; the meaning of each screen number is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A2FF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A2FF8 */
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

extern int D_00111440;
extern int D_00111444;
extern int D_00111448;
extern char D_0011143C;
extern unsigned char D_0011144D;
extern char D_000FD58C;
extern int D_001117C0;
extern int D_001117C4;
extern Ctx_0B8AC8 D_00111718;
extern char D_0010D190[];

extern unsigned int func_0B1548(void);
extern unsigned int func_096550(void);
extern unsigned int func_067270(int first, int second);
extern unsigned int func_0B0690(void);
extern unsigned int func_0B1000(void);
extern unsigned int func_0B0680(void);
extern void func_0B0958(int a);
extern unsigned int func_0E2BB8(void);
extern void func_0A2F98(void);
extern void func_0A2F18(void);
extern void func_01FD28(void);
extern int func_0A2DA0(void);
extern void func_0A2E20(void);
extern void func_0A2C80(void (*a)(void), void (*b)(void));
extern int func_096438(int a);
extern void func_0A2E50(void);
extern int func_08F6B0(int a);
extern void func_016950(int a, int b);
extern void func_09FD58(void);
extern void func_09FDD0(void);
extern void func_0A4F70(unsigned int value);
extern void func_024610(void);
extern int func_092C28(Ctx_0B8AC8 *c, int bits);
extern int func_08BB18(void *p);
extern void SND_SetGlobalMusicVolume(float v) __asm__("SND_SetGlobalMusicVolume__Ff");

static __inline__ long long overlayActive(void)
{
    long long r = 0;
    if (func_0B0690() && func_0B1000()) {
        int t = D_00111440 != 1;
        r = t;
    }
    return r;
}

void func_0A2FF8(void) {
    int bits;
    long long flag;
    St_0B8AC8 st;
    int k;
    Item_0B8AC8 *it;

    if (func_0B1548())
        return;
    bits = func_067270(0x6B10, func_096550());
    flag = overlayActive();
    if (flag & 0xFF) {
        st = func_0B0680();
        switch (st) {
        case 2:
            func_0B0958(0);
            if (D_00111440 == st)
                D_00111440 = 4;
            if (D_00111444 == 1) {
                D_001117C0 = func_0E2BB8();
                D_00111440 = 4;
                D_00111444 = 0;
            }
            if (D_00111448 == 1)
                D_00111448 = 0;
            break;
        case 1:
            if (D_00111444 == 1) {
                D_00111444 = 2;
                func_0B0958(0);
                func_0A2F98();
                break;
            }
            if (D_00111440 == 2) {
                func_0B0958(0);
                func_0A2F18();
                break;
            }
            func_01FD28();
            func_0B0958(0);
            D_000FD58C = 0;
            SND_SetGlobalMusicVolume(0.0f);
            D_0011143C = st;
            func_0A2C80((void (*)(void))func_0A2DA0, func_0A2E20);
            func_096438(0x26);
            break;
        case 0:
        default:
            func_0A2E50();
            break;
        }
        return;
    }
    if (bits & 8) {
        func_08F6B0(7);
        func_016950(4, 0);
    } else if (bits & 0x1000) {
        func_08F6B0(0);
        func_08F6B0(7);
        if (D_001117C4 != 0) {
            func_096438(D_001117C4);
            D_001117C4 = 0;
        } else {
            func_096438(3);
        }
    } else if (bits & 0x4000) {
        it = D_00111718.items[D_00111718.cur];
        if (it->active) {
            k = it->kind;
            if (k == 1000) {
                func_09FD58();
            } else if (k == 1001) {
                func_09FDD0();
            } else if (k == 1002 ? 1 : k == 1003) {
                func_0A2E50();
            } else if (k == 0) {
                func_016950(4, 0);
            } else {
                func_08F6B0(6);
                if (k == 10)
                    func_0A4F70(6);
                func_096438(k);
            }
            func_08F6B0(1);
        }
    } else {
        if (D_0011144D) {
            if (D_00111444 == 0) {
                func_024610();
                D_0011144D = 0;
            }
        }
        func_092C28(&D_00111718, bits);
    }
    D_00111718.result = func_08BB18(D_0010D190);
}
