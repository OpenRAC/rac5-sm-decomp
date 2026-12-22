/* RAC5 role
 * Symbol: func_0147B8
 * Name: StartLevelSystems
 * Kind: inferred
 * Subsystem: Level / Start-up
 * Confidence: medium
 * Behavior: Prepares a level after its data is loaded. It registers the
 *   sound fix-ups of two wad assets, clears an eight-entry handle table,
 *   starts the draw and other subsystems and, when the level data check
 *   succeeds, runs the setup calls. It then converts the type 0 asset and
 *   every type 1 asset of the current wad and stores the resulting handles and
 *   their count.
 * Evidence: func_089108 and func_089140 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_100F50 registers sound signature
 *   fix-ups, and func_100A78 and func_100A40 walk the wad assets of one type.
 *   D_00177C70 is tested against single level numbers. The purpose of the
 *   handles in D_00181710 is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0147B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0147B8 */
extern unsigned int D_0014E750;
extern void *D_0014E754;
extern unsigned int D_0014E628;
extern unsigned int D_001816F0[8];
extern int D_00177C70;
extern unsigned int D_0014E624;
extern unsigned char D_001554EC;
extern void *D_00165E6C;
extern unsigned int D_00181710[];
extern unsigned char D_0014E62C;

extern unsigned int *func_1010A8(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_100AC0(unsigned int signature, int type, void *header);
extern void func_100F50(void *first, void *second);
extern char *func_101068(int type);
extern int func_1012D0(char *rec);
extern void func_0824F0(void);
extern void func_089108(void);
extern void func_089140(int a, int b, int c);
extern void func_0874D0(void);
extern void func_0874E8(int value);
extern void func_08DCF8(void);
extern void func_08DD20(int first, int second);
extern void func_02BA58(void);
extern void func_02BAA0(int value);
extern int func_021FB0(unsigned int level);
extern int func_1013C8(void);
extern int func_014F88(void);
extern void func_014780(void);
extern void func_06FAB0(void);
extern float func_0141A0(int value);
extern void func_0129A8(float value);
extern void func_015AE8(void);
extern void func_02C4D0(void);
extern void func_025440(void);
extern void func_06FC08(void);
extern int func_101DE0(char *asset, int mode);
extern char *func_100A78(int type, void *lists);
extern char *func_100A40(char *asset);
extern void func_002330(void);
extern void func_1013C0(void);
extern void func_015B18(void);

void func_0147B8(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_1010A8(0xAA32989D, 4);
    b = func_100AC0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_100F50(a, b + 0x30);
        D_0014E750 = a[1] & 0xFFFFFF;
        D_0014E754 = a + 2;
    } else {
        D_0014E750 = 0;
        D_0014E754 = 0;
    }
    D_0014E628 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001816F0[i] = 0xFFFFFFFF;
    }
    func_1012D0(func_101068(2));
    func_0824F0();
    func_089108();
    func_089140(0x200, 0x100000, 0x10000);
    func_0874D0();
    func_0874E8(0x40000);
    func_08DCF8();
    if (D_00177C70 == 8) {
        func_08DD20(0x27, 0x1000);
    } else if (D_00177C70 == 10) {
        func_08DD20(0x35, 0x1000);
    } else {
        func_08DD20(0x40, 0x1000);
    }
    func_02BA58();
    func_02BAA0(0x200);
    func_021FB0(D_00177C70);
    if (func_1013C8() != 0) {
        func_014F88();
        func_014780();
        D_001554EC = 1;
        func_06FAB0();
        func_0129A8(func_0141A0(D_00177C70));
        func_015AE8();
        func_02C4D0();
        func_025440();
        func_06FC08();
        D_001554EC = 0;
    }
    r = func_101068(0);
    if (r != 0) {
        D_0014E624 = func_101DE0(r, 1);
    } else {
        D_0014E624 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_100A78(1, D_00165E6C);
    if (e != 0) {
        unsigned int *slot = D_00181710;
        do {
            *slot = func_101DE0(e, 1);
            n++;
            e = func_100A40(e);
            slot++;
        } while (e != 0);
    }
    D_0014E62C = n;
    func_002330();
    ((void (*)(const char *config))func_1013C0)(config);
    func_015B18();
}
