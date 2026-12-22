/* RAC5 role
 * Symbol: func_017878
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
 * Evidence: func_0981D0 and func_098208 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_1285C8 registers sound signature
 *   fix-ups, and func_128098 and func_128060 walk the wad assets of one type.
 *   D_002336F0 is tested against single level numbers. The purpose of the
 *   handles in D_0024A990 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x017878; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x017878 */
extern unsigned int D_00207A50;
extern void *D_00207A54;
extern unsigned int D_00207928;
extern unsigned int D_0024A970[8];
extern int D_002336F0;
extern unsigned int D_00207924;
extern unsigned char D_0020E7EC;
extern void *D_0021F50C;
extern unsigned int D_0024A990[];
extern unsigned char D_0020792C;

extern unsigned int *func_128720(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_1280E0(unsigned int signature, int type, void *header);
extern void func_1285C8(void *first, void *second);
extern char *func_1286E0(int type);
extern int func_128948(char *rec);
extern void func_091350(void);
extern void func_0981D0(void);
extern void func_098208(int a, int b, int c);
extern void func_096330(void);
extern void func_096348(int value);
extern void func_09F3D0(void);
extern void func_09F3F8(int first, int second);
extern void func_033AA0(void);
extern void func_033AE8(int value);
extern int func_027500(unsigned int level);
extern int func_128A40(void);
extern int func_018120(void);
extern void func_017840(void);
extern void func_07CEB8(void);
extern float func_017260(int value);
extern void func_013110(float value);
extern void func_018CB0(void);
extern void func_034518(void);
extern void func_02ACA0(void);
extern void func_07D010(void);
extern int func_129458(char *asset, int mode);
extern char *func_128098(int type, void *lists);
extern char *func_128060(char *asset);
extern void func_0025E8(void);
extern void func_128A38(void);
extern void func_018CE0(void);

void func_017878(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_128720(0xAA32989D, 4);
    b = func_1280E0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_1285C8(a, b + 0x30);
        D_00207A50 = a[1] & 0xFFFFFF;
        D_00207A54 = a + 2;
    } else {
        D_00207A50 = 0;
        D_00207A54 = 0;
    }
    D_00207928 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0024A970[i] = 0xFFFFFFFF;
    }
    func_128948(func_1286E0(2));
    func_091350();
    func_0981D0();
    func_098208(0x200, 0x100000, 0x10000);
    func_096330();
    func_096348(0x40000);
    func_09F3D0();
    if (D_002336F0 == 8) {
        func_09F3F8(0x27, 0x1000);
    } else if (D_002336F0 == 10) {
        func_09F3F8(0x35, 0x1000);
    } else {
        func_09F3F8(0x40, 0x1000);
    }
    func_033AA0();
    func_033AE8(0x200);
    func_027500(D_002336F0);
    if (func_128A40() != 0) {
        func_018120();
        func_017840();
        D_0020E7EC = 1;
        func_07CEB8();
        func_013110(func_017260(D_002336F0));
        func_018CB0();
        func_034518();
        func_02ACA0();
        func_07D010();
        D_0020E7EC = 0;
    }
    r = func_1286E0(0);
    if (r != 0) {
        D_00207924 = func_129458(r, 1);
    } else {
        D_00207924 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_128098(1, D_0021F50C);
    if (e != 0) {
        unsigned int *slot = D_0024A990;
        do {
            *slot = func_129458(e, 1);
            n++;
            e = func_128060(e);
            slot++;
        } while (e != 0);
    }
    D_0020792C = n;
    func_0025E8();
    ((void (*)(const char *config))func_128A38)(config);
    func_018CE0();
}
