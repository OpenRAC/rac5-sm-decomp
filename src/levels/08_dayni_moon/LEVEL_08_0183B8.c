/* RAC5 role
 * Symbol: func_0183B8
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
 * Evidence: func_0A04E8 and func_0A0520 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_13B898 registers sound signature
 *   fix-ups, and func_13B368 and func_13B330 walk the wad assets of one type.
 *   D_00264470 is tested against single level numbers. The purpose of the
 *   handles in D_0027ED90 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0183B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0183B8 */
extern unsigned int D_00237F50;
extern void *D_00237F54;
extern unsigned int D_00237E28;
extern unsigned int D_0027ED70[8];
extern int D_00264470;
extern unsigned int D_00237E24;
extern unsigned char D_0023F02C;
extern void *D_0024FD4C;
extern unsigned int D_0027ED90[];
extern unsigned char D_00237E2C;

extern unsigned int *func_13B9F0(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_13B3B0(unsigned int signature, int type, void *header);
extern void func_13B898(void *first, void *second);
extern char *func_13B9B0(int type);
extern int func_13BC18(char *rec);
extern void func_099640(void);
extern void func_0A04E8(void);
extern void func_0A0520(int a, int b, int c);
extern void func_09E620(void);
extern void func_09E638(int value);
extern void func_0A9F48(void);
extern void func_0A9F70(int first, int second);
extern void func_03A6D8(void);
extern void func_03A720(int value);
extern int func_027C48(unsigned int level);
extern int func_13BD10(void);
extern int func_018C08(void);
extern void func_018380(void);
extern void func_085048(void);
extern float func_017DA0(int value);
extern void func_013158(float value);
extern void func_019890(void);
extern void func_03B150(void);
extern void func_02B620(void);
extern void func_0851A0(void);
extern int func_13C728(char *asset, int mode);
extern char *func_13B368(int type, void *lists);
extern char *func_13B330(char *asset);
extern void func_0025E0(void);
extern void func_13BD08(void);
extern void func_0198C0(void);

void func_0183B8(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_13B9F0(0xAA32989D, 4);
    b = func_13B3B0(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_13B898(a, b + 0x30);
        D_00237F50 = a[1] & 0xFFFFFF;
        D_00237F54 = a + 2;
    } else {
        D_00237F50 = 0;
        D_00237F54 = 0;
    }
    D_00237E28 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_0027ED70[i] = 0xFFFFFFFF;
    }
    func_13BC18(func_13B9B0(2));
    func_099640();
    func_0A04E8();
    func_0A0520(0x200, 0x100000, 0x10000);
    func_09E620();
    func_09E638(0x40000);
    func_0A9F48();
    if (D_00264470 == 8) {
        func_0A9F70(0x27, 0x1000);
    } else if (D_00264470 == 10) {
        func_0A9F70(0x35, 0x1000);
    } else {
        func_0A9F70(0x40, 0x1000);
    }
    func_03A6D8();
    func_03A720(0x200);
    func_027C48(D_00264470);
    if (func_13BD10() != 0) {
        func_018C08();
        func_018380();
        D_0023F02C = 1;
        func_085048();
        func_013158(func_017DA0(D_00264470));
        func_019890();
        func_03B150();
        func_02B620();
        func_0851A0();
        D_0023F02C = 0;
    }
    r = func_13B9B0(0);
    if (r != 0) {
        D_00237E24 = func_13C728(r, 1);
    } else {
        D_00237E24 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_13B368(1, D_0024FD4C);
    if (e != 0) {
        unsigned int *slot = D_0027ED90;
        do {
            *slot = func_13C728(e, 1);
            n++;
            e = func_13B330(e);
            slot++;
        } while (e != 0);
    }
    D_00237E2C = n;
    func_0025E0();
    ((void (*)(const char *config))func_13BD08)(config);
    func_0198C0();
}
