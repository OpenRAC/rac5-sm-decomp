/* RAC5 role
 * Symbol: func_016318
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
 * Evidence: func_091158 and func_091190 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_1209B8 registers sound signature
 *   fix-ups, and func_120488 and func_120450 walk the wad assets of one type.
 *   D_00209670 is tested against single level numbers. The purpose of the
 *   handles in D_0021C890 is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x016318; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x016318 */
extern unsigned int D_001DE2D0;
extern void *D_001DE2D4;
extern unsigned int D_001DE1A8;
extern unsigned int D_0021C870[8];
extern int D_00209670;
extern unsigned int D_001DE1A4;
extern unsigned char D_001E506C;
extern void *D_001F5A8C;
extern unsigned int D_0021C890[];
extern unsigned char D_001DE1AC;

extern unsigned int *func_120B10(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_1204D0(unsigned int signature, int type, void *header);
extern void func_1209B8(void *first, void *second);
extern char *func_120AD0(int type);
extern int func_120D38(char *rec);
extern void func_08A370(void);
extern void func_091158(void);
extern void func_091190(int a, int b, int c);
extern void func_08F350(void);
extern void func_08F368(int value);
extern void func_099E20(void);
extern void func_099E48(int first, int second);
extern void func_0322B0(void);
extern void func_0322F8(int value);
extern int func_025AD0(unsigned int level);
extern int func_120E30(void);
extern int func_016BC0(void);
extern void func_0162E0(void);
extern void func_076CB8(void);
extern float func_015D00(int value);
extern void func_0130D8(float value);
extern void func_017750(void);
extern void func_032D28(void);
extern void func_029290(void);
extern void func_076E10(void);
extern int func_121848(char *asset, int mode);
extern char *func_120488(int type, void *lists);
extern char *func_120450(char *asset);
extern void func_0025C0(void);
extern void func_120E28(void);
extern void func_017780(void);

void func_016318(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_120B10(0xAA32989D, 4);
    b = func_1204D0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_1209B8(a, b + 0x30);
        D_001DE2D0 = a[1] & 0xFFFFFF;
        D_001DE2D4 = a + 2;
    } else {
        D_001DE2D0 = 0;
        D_001DE2D4 = 0;
    }
    D_001DE1A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0021C870[i] = 0xFFFFFFFF;
    }
    func_120D38(func_120AD0(2));
    func_08A370();
    func_091158();
    func_091190(0x200, 0x100000, 0x10000);
    func_08F350();
    func_08F368(0x40000);
    func_099E20();
    if (D_00209670 == 8) {
        func_099E48(0x27, 0x1000);
    } else if (D_00209670 == 10) {
        func_099E48(0x35, 0x1000);
    } else {
        func_099E48(0x40, 0x1000);
    }
    func_0322B0();
    func_0322F8(0x200);
    func_025AD0(D_00209670);
    if (func_120E30() != 0) {
        func_016BC0();
        func_0162E0();
        D_001E506C = 1;
        func_076CB8();
        func_0130D8(func_015D00(D_00209670));
        func_017750();
        func_032D28();
        func_029290();
        func_076E10();
        D_001E506C = 0;
    }
    r = func_120AD0(0);
    if (r != 0) {
        D_001DE1A4 = func_121848(r, 1);
    } else {
        D_001DE1A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_120488(1, D_001F5A8C);
    if (e != 0) {
        unsigned int *slot = D_0021C890;
        do {
            *slot = func_121848(e, 1);
            n++;
            e = func_120450(e);
            slot++;
        } while (e != 0);
    }
    D_001DE1AC = n;
    func_0025C0();
    ((void (*)(const char *config))func_120E28)(config);
    func_017780();
}
