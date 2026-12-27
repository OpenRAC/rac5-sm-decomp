/* RAC5 role
 * Symbol: func_11CFA8
 * Name: UpdateProfileCardMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Handles menu navigation and the card operation for slot 20. Shows 0x1924
 *   while waiting, then returns to the menu or offers a retry with 0x1923.
 * Evidence: UpdateProfileCreateMenu calls this routine. In state 4, func_10E908 decides
 *   whether to include retry label 0x194E alongside 0x1649.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11E1E8
 */
typedef struct Handler {
    char pad00[0xD0];
    void (*fn)(int, int);
    int arg;
    int arg2;
} Handler;

typedef struct Mgr {
    char pad00[0x1C];
    void *f1C;
} Mgr;

extern int D_001BBA90;
extern char D_001BA768;
extern Mgr D_002E1910;
extern char D_001ABF30[];

extern int func_10EC10(int a);
extern int func_10E728(int a);
extern int func_10E908(int a);
extern int func_10E7A8(void);
extern void *func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_0C5128(void);
extern int func_0C5138(void);
extern void func_0C5400(int a);
extern int func_018260(int a, int b);
extern unsigned int func_078F38(int a);
extern int func_0A40A8(int a);
extern int func_0AAEE0(void *obj);
extern Handler *func_0A8430(Mgr *m);
extern int func_0A76D0(Mgr *m, unsigned int f);
extern void *func_0A0430(void *p);

void func_11CFA8(void *obj)
{
    int r;
    unsigned int flags;
    Handler *h;

    switch (D_001BBA90) {
    case 1:
        if (func_10EC10(0x14) != 0) {
            D_001BA768 = 1;
            D_001BBA90 = 2;
        } else {
            func_0C5620(0, func_10DFE0(0x1924), 0, 0);
            func_0C5658(0x19);
        }
        break;
    case 2:
        D_001BA768 = 1;
        if (func_10E728(1) != 0) {
            func_0C5620(0, func_10DFE0(0x1924), 0, 0);
            func_0C5658(0x19);
        } else {
            D_001BA768 = 0;
            if (func_10E908(0) == 0) {
                D_001BBA90 = 4;
            } else if (func_10E7A8() != 0) {
                D_001BBA90 = 4;
            } else {
                D_001BBA90 = 0;
            }
        }
        break;
    case 4:
        if (func_10E908(0) == 0) {
            func_0C5620(1, func_10DFE0(0x1923), func_10DFE0(0x1649), 0);
            if (func_0C5128() == 2) {
                if (func_0C5138() != 0) {
                    func_0C5400(0);
                }
                func_018260(0, 1);
            }
        } else {
            func_0C5620(3, func_10DFE0(0x1923), func_10DFE0(0x194E), func_10DFE0(0x1649));
            r = func_0C5128();
            if (r == 1) {
                func_0C5620(0, func_10DFE0(0x1920), 0, 0);
                D_001BBA90 = r;
            } else if (r == 2) {
                if (func_0C5138() != 0) {
                    func_0C5400(0);
                }
                func_018260(0, 1);
            }
        }
        break;
    case 0:
        flags = func_078F38(0x6B10);
        if (flags & 0x1000) {
            func_0A40A8(0);
            func_0A40A8(7);
            func_0AAEE0(obj);
            break;
        }
        if (flags & 0x4000) {
            h = func_0A8430(&D_002E1910);
            if (h != 0) {
                h->fn(h->arg, h->arg2);
            }
        }
        func_0A76D0(&D_002E1910, flags & 0xFFFFEFFF);
        D_002E1910.f1C = func_0A0430(D_001ABF30);
        break;
    }
}
