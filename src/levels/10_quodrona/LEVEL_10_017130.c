/* RAC5 role
 * Symbol: func_017130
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
 * Evidence: func_098910 and func_098948 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_1281C0 registers sound signature
 *   fix-ups, and func_127C90 and func_127C58 walk the wad assets of one type.
 *   D_00223780 is tested against single level numbers. The purpose of the
 *   handles in D_00238F10 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x017130; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x017130 */
extern unsigned int D_001F83D0;
extern void *D_001F83D4;
extern unsigned int D_001F82A8;
extern unsigned int D_00238EF0[8];
extern int D_00223780;
extern unsigned int D_001F82A4;
extern unsigned char D_001FF16C;
extern void *D_0020FAEC;
extern unsigned int D_00238F10[];
extern unsigned char D_001F82AC;

extern unsigned int *func_128318(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_127CD8(unsigned int signature, int type, void *header);
extern void func_1281C0(void *first, void *second);
extern char *func_1282D8(int type);
extern int func_128540(char *rec);
extern void func_091A90(void);
extern void func_098910(void);
extern void func_098948(int a, int b, int c);
extern void func_096A70(void);
extern void func_096A88(int value);
extern void func_0A0728(void);
extern void func_0A0750(int first, int second);
extern void func_033FB8(void);
extern void func_034000(int value);
extern int func_026F00(unsigned int level);
extern int func_128638(void);
extern int func_0179D8(void);
extern void func_0170F8(void);
extern void func_07D708(void);
extern float func_016B18(int value);
extern void func_012E98(float value);
extern void func_018538(void);
extern void func_034A30(void);
extern void func_02AC80(void);
extern void func_07D860(void);
extern int func_129050(char *asset, int mode);
extern char *func_127C90(int type, void *lists);
extern char *func_127C58(char *asset);
extern void func_002370(void);
extern void func_128630(void);
extern void func_018568(void);

void func_017130(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_128318(0xAA32989D, 4);
    b = func_127CD8(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_1281C0(a, b + 0x30);
        D_001F83D0 = a[1] & 0xFFFFFF;
        D_001F83D4 = a + 2;
    } else {
        D_001F83D0 = 0;
        D_001F83D4 = 0;
    }
    D_001F82A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_00238EF0[i] = 0xFFFFFFFF;
    }
    func_128540(func_1282D8(2));
    func_091A90();
    func_098910();
    func_098948(0x200, 0x100000, 0x10000);
    func_096A70();
    func_096A88(0x40000);
    func_0A0728();
    if (D_00223780 == 8) {
        func_0A0750(0x27, 0x1000);
    } else if (D_00223780 == 10) {
        func_0A0750(0x35, 0x1000);
    } else {
        func_0A0750(0x40, 0x1000);
    }
    func_033FB8();
    func_034000(0x200);
    func_026F00(D_00223780);
    if (func_128638() != 0) {
        func_0179D8();
        func_0170F8();
        D_001FF16C = 1;
        func_07D708();
        func_012E98(func_016B18(D_00223780));
        func_018538();
        func_034A30();
        func_02AC80();
        func_07D860();
        D_001FF16C = 0;
    }
    r = func_1282D8(0);
    if (r != 0) {
        D_001F82A4 = func_129050(r, 1);
    } else {
        D_001F82A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_127C90(1, D_0020FAEC);
    if (e != 0) {
        unsigned int *slot = D_00238F10;
        do {
            *slot = func_129050(e, 1);
            n++;
            e = func_127C58(e);
            slot++;
        } while (e != 0);
    }
    D_001F82AC = n;
    func_002370();
    ((void (*)(const char *config))func_128630)(config);
    func_018568();
}
