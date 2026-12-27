/* RAC5 role
 * Symbol: func_017940
 * Name: HandleMissingCard
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Report a missing memory card until it appears. Offer OK and Cancel on page 1
 *   or just OK elsewhere.
 * Evidence: Text 0x1AA1 names slot 1. func_0207B0 redirects to state 29 when the card
 *   returns. Only OK on page 1 leads to state 32.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018AB8
 */
extern int D_000304AC;

extern int func_0205B8(int a);
extern int func_0207B0(int a);
extern void func_022988(int *p, int v);
extern void func_0229A0(int *p, int a1);
extern char *func_01F778(int id);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);
extern int func_013BF0(void);
extern int func_013C00(void);
extern void func_013EC0(int a);

void func_017940(int *o)
{
    int kind;
    char *a;
    char *b;
    char *c;

    if (func_0205B8(1)) {
        func_022988(o, 0x1C);
        return;
    }
    if (func_0207B0(0)) {
        func_0229A0(o, 0x1D);
        return;
    }
    if (D_000304AC == 1) {
        a = func_01F778(0x1AA1);
        b = func_01F778(0x173C);
        func_0140E0(3, (const char *)a, (const char *)b, (const char *)((int)func_01F778(0x1649)));
    } else {
        c = func_01F778(0x1AA1);
        func_0140E0(1, (const char *)c, (const char *)((int)func_01F778(0x164B)), 0);
    }
    func_014118(10);
    kind = func_013BF0();
    if (func_013C00()) {
        switch (kind) {
        case 1:
            func_013EC0(0);
            if (D_000304AC == 1) {
                func_0229A0(o, 0x20);
            } else {
                func_0229A0(o, 0x1E);
            }
            break;
        case 2:
            func_013EC0(0);
            func_0229A0(o, 0x1E);
            break;
        }
    }
}
