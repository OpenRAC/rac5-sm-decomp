/* RAC5 role
 * Symbol: func_017160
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
 * Evidence: func_095AA8 and func_095AE0 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_125CD8 registers sound signature
 *   fix-ups, and func_1257A8 and func_125770 walk the wad assets of one type.
 *   D_002096F0 is tested against single level numbers. The purpose of the
 *   handles in D_0021B810 is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x017160; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x017160 */
extern unsigned int D_001DE750;
extern void *D_001DE754;
extern unsigned int D_001DE628;
extern unsigned int D_0021B7F0[8];
extern int D_002096F0;
extern unsigned int D_001DE624;
extern unsigned char D_001E54EC;
extern void *D_001F5F0C;
extern unsigned int D_0021B810[];
extern unsigned char D_001DE62C;

extern unsigned int *func_125E30(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_1257F0(unsigned int signature, int type, void *header);
extern void func_125CD8(void *first, void *second);
extern char *func_125DF0(int type);
extern int func_126058(char *rec);
extern void func_08EE18(void);
extern void func_095AA8(void);
extern void func_095AE0(int a, int b, int c);
extern void func_093DF8(void);
extern void func_093E10(int value);
extern void func_09DC00(void);
extern void func_09DC28(int first, int second);
extern void func_033570(void);
extern void func_0335B8(int value);
extern int func_026360(unsigned int level);
extern int func_126150(void);
extern int func_0179E0(void);
extern void func_017128(void);
extern void func_07A778(void);
extern float func_016B48(int value);
extern void func_0130F0(float value);
extern void func_018570(void);
extern void func_033FE8(void);
extern void func_029B20(void);
extern void func_07A8D0(void);
extern int func_126B68(char *asset, int mode);
extern char *func_1257A8(int type, void *lists);
extern char *func_125770(char *asset);
extern void func_0025C0(void);
extern void func_126148(void);
extern void func_0185A0(void);

void func_017160(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_125E30(0xAA32989D, 4);
    b = func_1257F0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_125CD8(a, b + 0x30);
        D_001DE750 = a[1] & 0xFFFFFF;
        D_001DE754 = a + 2;
    } else {
        D_001DE750 = 0;
        D_001DE754 = 0;
    }
    D_001DE628 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0021B7F0[i] = 0xFFFFFFFF;
    }
    func_126058(func_125DF0(2));
    func_08EE18();
    func_095AA8();
    func_095AE0(0x200, 0x100000, 0x10000);
    func_093DF8();
    func_093E10(0x40000);
    func_09DC00();
    if (D_002096F0 == 8) {
        func_09DC28(0x27, 0x1000);
    } else if (D_002096F0 == 10) {
        func_09DC28(0x35, 0x1000);
    } else {
        func_09DC28(0x40, 0x1000);
    }
    func_033570();
    func_0335B8(0x200);
    func_026360(D_002096F0);
    if (func_126150() != 0) {
        func_0179E0();
        func_017128();
        D_001E54EC = 1;
        func_07A778();
        func_0130F0(func_016B48(D_002096F0));
        func_018570();
        func_033FE8();
        func_029B20();
        func_07A8D0();
        D_001E54EC = 0;
    }
    r = func_125DF0(0);
    if (r != 0) {
        D_001DE624 = func_126B68(r, 1);
    } else {
        D_001DE624 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_1257A8(1, D_001F5F0C);
    if (e != 0) {
        unsigned int *slot = D_0021B810;
        do {
            *slot = func_126B68(e, 1);
            n++;
            e = func_125770(e);
            slot++;
        } while (e != 0);
    }
    D_001DE62C = n;
    func_0025C0();
    ((void (*)(const char *config))func_126148)(config);
    func_0185A0();
}
