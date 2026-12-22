/* RAC5 role
 * Symbol: func_018458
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
 * Evidence: func_09EB18 and func_09EB50 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_130710 registers sound signature
 *   fix-ups, and func_1301E0 and func_1301A8 walk the wad assets of one type.
 *   D_0022F770 is tested against single level numbers. The purpose of the
 *   handles in D_00247010 is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x018458; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x018458 */
extern unsigned int D_00204050;
extern void *D_00204054;
extern unsigned int D_00203F28;
extern unsigned int D_00246FF0[8];
extern int D_0022F770;
extern unsigned int D_00203F24;
extern unsigned char D_0020B12C;
extern void *D_0021BE4C;
extern unsigned int D_00247010[];
extern unsigned char D_00203F2C;

extern unsigned int *func_130868(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_130228(unsigned int signature, int type, void *header);
extern void func_130710(void *first, void *second);
extern char *func_130828(int type);
extern int func_130A90(char *rec);
extern void func_097DF0(void);
extern void func_09EB18(void);
extern void func_09EB50(int a, int b, int c);
extern void func_09CDD0(void);
extern void func_09CDE8(int value);
extern void func_0A5F38(void);
extern void func_0A5F60(int first, int second);
extern void func_03A2A8(void);
extern void func_03A2F0(int value);
extern int func_027E08(unsigned int level);
extern int func_130B88(void);
extern int func_018CA8(void);
extern void func_018420(void);
extern void func_0839A8(void);
extern float func_017E40(int value);
extern void func_0130D8(float value);
extern void func_019930(void);
extern void func_03AD20(void);
extern void func_02B670(void);
extern void func_083B00(void);
extern int func_1315A0(char *asset, int mode);
extern char *func_1301E0(int type, void *lists);
extern char *func_1301A8(char *asset);
extern void func_0025C0(void);
extern void func_130B80(void);
extern void func_019960(void);

void func_018458(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_130868(0xAA32989D, 4);
    b = func_130228(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_130710(a, b + 0x30);
        D_00204050 = a[1] & 0xFFFFFF;
        D_00204054 = a + 2;
    } else {
        D_00204050 = 0;
        D_00204054 = 0;
    }
    D_00203F28 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_00246FF0[i] = 0xFFFFFFFF;
    }
    func_130A90(func_130828(2));
    func_097DF0();
    func_09EB18();
    func_09EB50(0x200, 0x100000, 0x10000);
    func_09CDD0();
    func_09CDE8(0x40000);
    func_0A5F38();
    if (D_0022F770 == 8) {
        func_0A5F60(0x27, 0x1000);
    } else if (D_0022F770 == 10) {
        func_0A5F60(0x35, 0x1000);
    } else {
        func_0A5F60(0x40, 0x1000);
    }
    func_03A2A8();
    func_03A2F0(0x200);
    func_027E08(D_0022F770);
    if (func_130B88() != 0) {
        func_018CA8();
        func_018420();
        D_0020B12C = 1;
        func_0839A8();
        func_0130D8(func_017E40(D_0022F770));
        func_019930();
        func_03AD20();
        func_02B670();
        func_083B00();
        D_0020B12C = 0;
    }
    r = func_130828(0);
    if (r != 0) {
        D_00203F24 = func_1315A0(r, 1);
    } else {
        D_00203F24 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_1301E0(1, D_0021BE4C);
    if (e != 0) {
        unsigned int *slot = D_00247010;
        do {
            *slot = func_1315A0(e, 1);
            n++;
            e = func_1301A8(e);
            slot++;
        } while (e != 0);
    }
    D_00203F2C = n;
    func_0025C0();
    ((void (*)(const char *config))func_130B80)(config);
    func_019960();
}
