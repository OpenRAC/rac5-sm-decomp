/* RAC5 role
 * Symbol: func_017AC8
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
 * Evidence: func_098448 and func_098480 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_12A360 registers sound signature
 *   fix-ups, and func_129E30 and func_129DF8 walk the wad assets of one type.
 *   D_0021A7F0 is tested against single level numbers. The purpose of the
 *   handles in D_0022FB10 is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x017AC8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x017AC8 */
extern unsigned int D_001EF3D0;
extern void *D_001EF3D4;
extern unsigned int D_001EF2A8;
extern unsigned int D_0022FAF0[8];
extern int D_0021A7F0;
extern unsigned int D_001EF2A4;
extern unsigned char D_001F616C;
extern void *D_00206E8C;
extern unsigned int D_0022FB10[];
extern unsigned char D_001EF2AC;

extern unsigned int *func_12A4B8(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_129E78(unsigned int signature, int type, void *header);
extern void func_12A360(void *first, void *second);
extern char *func_12A478(int type);
extern int func_12A6E0(char *rec);
extern void func_091720(void);
extern void func_098448(void);
extern void func_098480(int a, int b, int c);
extern void func_096700(void);
extern void func_096718(int value);
extern void func_09F648(void);
extern void func_09F670(int first, int second);
extern void func_035860(void);
extern void func_0358A8(int value);
extern int func_027620(unsigned int level);
extern int func_12A7D8(void);
extern int func_018318(void);
extern void func_017A90(void);
extern void func_07D0D8(void);
extern float func_0174B0(int value);
extern void func_0130F0(float value);
extern void func_018EA8(void);
extern void func_0362D8(void);
extern void func_02AEA8(void);
extern void func_07D230(void);
extern int func_12B1F0(char *asset, int mode);
extern char *func_129E30(int type, void *lists);
extern char *func_129DF8(char *asset);
extern void func_0025C0(void);
extern void func_12A7D0(void);
extern void func_018ED8(void);

void func_017AC8(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_12A4B8(0xAA32989D, 4);
    b = func_129E78(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_12A360(a, b + 0x30);
        D_001EF3D0 = a[1] & 0xFFFFFF;
        D_001EF3D4 = a + 2;
    } else {
        D_001EF3D0 = 0;
        D_001EF3D4 = 0;
    }
    D_001EF2A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0022FAF0[i] = 0xFFFFFFFF;
    }
    func_12A6E0(func_12A478(2));
    func_091720();
    func_098448();
    func_098480(0x200, 0x100000, 0x10000);
    func_096700();
    func_096718(0x40000);
    func_09F648();
    if (D_0021A7F0 == 8) {
        func_09F670(0x27, 0x1000);
    } else if (D_0021A7F0 == 10) {
        func_09F670(0x35, 0x1000);
    } else {
        func_09F670(0x40, 0x1000);
    }
    func_035860();
    func_0358A8(0x200);
    func_027620(D_0021A7F0);
    if (func_12A7D8() != 0) {
        func_018318();
        func_017A90();
        D_001F616C = 1;
        func_07D0D8();
        func_0130F0(func_0174B0(D_0021A7F0));
        func_018EA8();
        func_0362D8();
        func_02AEA8();
        func_07D230();
        D_001F616C = 0;
    }
    r = func_12A478(0);
    if (r != 0) {
        D_001EF2A4 = func_12B1F0(r, 1);
    } else {
        D_001EF2A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_129E30(1, D_00206E8C);
    if (e != 0) {
        unsigned int *slot = D_0022FB10;
        do {
            *slot = func_12B1F0(e, 1);
            n++;
            e = func_129DF8(e);
            slot++;
        } while (e != 0);
    }
    D_001EF2AC = n;
    func_0025C0();
    ((void (*)(const char *config))func_12A7D0)(config);
    func_018ED8();
}
