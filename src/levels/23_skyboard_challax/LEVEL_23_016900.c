/* RAC5 role
 * Symbol: func_016900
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
 * Evidence: func_08DDD0 and func_08DE08 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_11B1D8 registers sound signature
 *   fix-ups, and func_11ACA8 and func_11AC70 walk the wad assets of one type.
 *   D_001ED970 is tested against single level numbers. The purpose of the
 *   handles in D_001FCF90 is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x016900; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x016900 */
extern unsigned int D_001C27D0;
extern void *D_001C27D4;
extern unsigned int D_001C26A8;
extern unsigned int D_001FCF70[8];
extern int D_001ED970;
extern unsigned int D_001C26A4;
extern unsigned char D_001C956C;
extern void *D_001DA28C;
extern unsigned int D_001FCF90[];
extern unsigned char D_001C26AC;

extern unsigned int *func_11B330(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_11ACF0(unsigned int signature, int type, void *header);
extern void func_11B1D8(void *first, void *second);
extern char *func_11B2F0(int type);
extern int func_11B558(char *rec);
extern void func_087140(void);
extern void func_08DDD0(void);
extern void func_08DE08(int a, int b, int c);
extern void func_08C120(void);
extern void func_08C138(int value);
extern void func_096390(void);
extern void func_0963B8(int first, int second);
extern void func_02F038(void);
extern void func_02F080(int value);
extern int func_025378(unsigned int level);
extern int func_11B650(void);
extern int func_0170D0(void);
extern void func_0168C8(void);
extern void func_0744D8(void);
extern float func_0162E8(int value);
extern void func_0130E8(float value);
extern void func_017C60(void);
extern void func_02FAB0(void);
extern void func_028A18(void);
extern void func_074630(void);
extern int func_11C068(char *asset, int mode);
extern char *func_11ACA8(int type, void *lists);
extern char *func_11AC70(char *asset);
extern void func_0025C0(void);
extern void func_11B648(void);
extern void func_017C90(void);

void func_016900(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_11B330(0xAA32989D, 4);
    b = func_11ACF0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_11B1D8(a, b + 0x30);
        D_001C27D0 = a[1] & 0xFFFFFF;
        D_001C27D4 = a + 2;
    } else {
        D_001C27D0 = 0;
        D_001C27D4 = 0;
    }
    D_001C26A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001FCF70[i] = 0xFFFFFFFF;
    }
    func_11B558(func_11B2F0(2));
    func_087140();
    func_08DDD0();
    func_08DE08(0x200, 0x100000, 0x10000);
    func_08C120();
    func_08C138(0x40000);
    func_096390();
    if (D_001ED970 == 8) {
        func_0963B8(0x27, 0x1000);
    } else if (D_001ED970 == 10) {
        func_0963B8(0x35, 0x1000);
    } else {
        func_0963B8(0x40, 0x1000);
    }
    func_02F038();
    func_02F080(0x200);
    func_025378(D_001ED970);
    if (func_11B650() != 0) {
        func_0170D0();
        func_0168C8();
        D_001C956C = 1;
        func_0744D8();
        func_0130E8(func_0162E8(D_001ED970));
        func_017C60();
        func_02FAB0();
        func_028A18();
        func_074630();
        D_001C956C = 0;
    }
    r = func_11B2F0(0);
    if (r != 0) {
        D_001C26A4 = func_11C068(r, 1);
    } else {
        D_001C26A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_11ACA8(1, D_001DA28C);
    if (e != 0) {
        unsigned int *slot = D_001FCF90;
        do {
            *slot = func_11C068(e, 1);
            n++;
            e = func_11AC70(e);
            slot++;
        } while (e != 0);
    }
    D_001C26AC = n;
    func_0025C0();
    ((void (*)(const char *config))func_11B648)(config);
    func_017C90();
}
