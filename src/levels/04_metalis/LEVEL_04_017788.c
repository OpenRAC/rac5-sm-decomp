/* RAC5 role
 * Symbol: func_017788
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
 * Evidence: func_09B550 and func_09B588 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_1367E0 registers sound signature
 *   fix-ups, and func_1362B0 and func_136278 walk the wad assets of one type.
 *   D_00234170 is tested against single level numbers. The purpose of the
 *   handles in D_0024A310 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x017788; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x017788 */
extern unsigned int D_00208550;
extern void *D_00208554;
extern unsigned int D_00208428;
extern unsigned int D_0024A2F0[8];
extern int D_00234170;
extern unsigned int D_00208424;
extern unsigned char D_0020F62C;
extern void *D_002202AC;
extern unsigned int D_0024A310[];
extern unsigned char D_0020842C;

extern unsigned int *func_136938(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_1362F8(unsigned int signature, int type, void *header);
extern void func_1367E0(void *first, void *second);
extern char *func_1368F8(int type);
extern int func_136B60(char *rec);
extern void func_094818(void);
extern void func_09B550(void);
extern void func_09B588(int a, int b, int c);
extern void func_0997F8(void);
extern void func_099810(int value);
extern void func_0A4860(void);
extern void func_0A4888(int first, int second);
extern void func_036EA8(void);
extern void func_036EF0(int value);
extern int func_0272B0(unsigned int level);
extern int func_136C58(void);
extern int func_017FB0(void);
extern void func_017750(void);
extern void func_080538(void);
extern float func_017170(int value);
extern void func_012F08(float value);
extern void func_018C08(void);
extern void func_037920(void);
extern void func_02AB50(void);
extern void func_080690(void);
extern int func_137670(char *asset, int mode);
extern char *func_1362B0(int type, void *lists);
extern char *func_136278(char *asset);
extern void func_0023C8(void);
extern void func_136C50(void);
extern void func_018C38(void);

void func_017788(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_136938(0xAA32989D, 4);
    b = func_1362F8(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_1367E0(a, b + 0x30);
        D_00208550 = a[1] & 0xFFFFFF;
        D_00208554 = a + 2;
    } else {
        D_00208550 = 0;
        D_00208554 = 0;
    }
    D_00208428 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0024A2F0[i] = 0xFFFFFFFF;
    }
    func_136B60(func_1368F8(2));
    func_094818();
    func_09B550();
    func_09B588(0x200, 0x100000, 0x10000);
    func_0997F8();
    func_099810(0x40000);
    func_0A4860();
    if (D_00234170 == 8) {
        func_0A4888(0x27, 0x1000);
    } else if (D_00234170 == 10) {
        func_0A4888(0x35, 0x1000);
    } else {
        func_0A4888(0x40, 0x1000);
    }
    func_036EA8();
    func_036EF0(0x200);
    func_0272B0(D_00234170);
    if (func_136C58() != 0) {
        func_017FB0();
        func_017750();
        D_0020F62C = 1;
        func_080538();
        func_012F08(func_017170(D_00234170));
        func_018C08();
        func_037920();
        func_02AB50();
        func_080690();
        D_0020F62C = 0;
    }
    r = func_1368F8(0);
    if (r != 0) {
        D_00208424 = func_137670(r, 1);
    } else {
        D_00208424 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_1362B0(1, D_002202AC);
    if (e != 0) {
        unsigned int *slot = D_0024A310;
        do {
            *slot = func_137670(e, 1);
            n++;
            e = func_136278(e);
            slot++;
        } while (e != 0);
    }
    D_0020842C = n;
    func_0023C8();
    ((void (*)(const char *config))func_136C50)(config);
    func_018C38();
}
