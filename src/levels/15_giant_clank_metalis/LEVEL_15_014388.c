/* RAC5 role
 * Symbol: func_014388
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
 * Evidence: func_07C3E0 and func_07C418 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_0EE188 registers sound signature
 *   fix-ups, and func_0EDCB0 and func_0EDC78 walk the wad assets of one type.
 *   D_0016EF70 is tested against single level numbers. The purpose of the
 *   handles in D_00177C90 is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x014388; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x014388 */
extern unsigned int D_00144038;
extern void *D_0014403C;
extern unsigned int D_00143F10;
extern unsigned int D_00177C70[8];
extern int D_0016EF70;
extern unsigned int D_00143F0C;
extern unsigned char D_0014ADEC;
extern void *D_0015B80C;
extern unsigned int D_00177C90[];
extern unsigned char D_00143F14;

extern void func_0EE2E0(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_0EDCF8(unsigned int signature, int type, void *header);
extern void func_0EE188(void *first, void *second);
extern char *func_0EE2A0(int type);
extern int func_0EE508(char *rec);
extern void func_0755E0(void);
extern void func_07C3E0(void);
extern void func_07C418(int a, int b, int c);
extern void func_07A5C0(void);
extern void func_07A5D8(int value);
extern void func_07FFB8(void);
extern void func_07FFE0(int first, int second);
extern void func_02B240(void);
extern void func_02B288(int value);
extern int func_021610(unsigned int level);
extern int func_0EE600(void);
extern int func_014B60(void);
extern void func_014350(void);
extern void func_061D80(void);
extern float func_013D70(int value);
extern void func_012780(float value);
extern void func_0156C0(void);
extern void func_02BCB8(void);
extern void func_024620(void);
extern void func_061ED8(void);
extern int func_0EF018(char *asset, int mode);
extern char *func_0EDCB0(int type, void *lists);
extern char *func_0EDC78(char *asset);
extern void func_002118(void);
extern void func_0EE5F8(void);
extern void func_0156F0(void);

void func_014388(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = ((unsigned int * (*)(unsigned int signature, int type))func_0EE2E0)(0xAA32989D, 4);
    b = func_0EDCF8(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_0EE188(a, b + 0x30);
        D_00144038 = a[1] & 0xFFFFFF;
        D_0014403C = a + 2;
    } else {
        D_00144038 = 0;
        D_0014403C = 0;
    }
    D_00143F10 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_00177C70[i] = 0xFFFFFFFF;
    }
    func_0EE508(func_0EE2A0(2));
    func_0755E0();
    func_07C3E0();
    func_07C418(0x200, 0x100000, 0x10000);
    func_07A5C0();
    func_07A5D8(0x40000);
    func_07FFB8();
    if (D_0016EF70 == 8) {
        func_07FFE0(0x27, 0x1000);
    } else if (D_0016EF70 == 10) {
        func_07FFE0(0x35, 0x1000);
    } else {
        func_07FFE0(0x40, 0x1000);
    }
    func_02B240();
    func_02B288(0x200);
    func_021610(D_0016EF70);
    if (func_0EE600() != 0) {
        func_014B60();
        func_014350();
        D_0014ADEC = 1;
        func_061D80();
        func_012780(func_013D70(D_0016EF70));
        func_0156C0();
        func_02BCB8();
        func_024620();
        func_061ED8();
        D_0014ADEC = 0;
    }
    r = func_0EE2A0(0);
    if (r != 0) {
        D_00143F0C = func_0EF018(r, 1);
    } else {
        D_00143F0C = 0xFFFFFFFF;
    }
    n = 0;
    e = func_0EDCB0(1, D_0015B80C);
    if (e != 0) {
        unsigned int *slot = D_00177C90;
        do {
            *slot = func_0EF018(e, 1);
            n++;
            e = func_0EDC78(e);
            slot++;
        } while (e != 0);
    }
    D_00143F14 = n;
    func_002118();
    ((void (*)(const char *config))func_0EE5F8)(config);
    func_0156F0();
}
