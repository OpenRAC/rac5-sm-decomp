/* RAC5 role
 * Symbol: func_016ED8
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
 * Evidence: func_094CF8 and func_094D30 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_1232F8 registers sound signature
 *   fix-ups, and func_122DC8 and func_122D90 walk the wad assets of one type.
 *   D_002043F0 is tested against single level numbers. The purpose of the
 *   handles in D_00217290 is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x016ED8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x016ED8 */
extern unsigned int D_001D91D0;
extern void *D_001D91D4;
extern unsigned int D_001D90A8;
extern unsigned int D_00217270[8];
extern int D_002043F0;
extern unsigned int D_001D90A4;
extern unsigned char D_001DFF6C;
extern void *D_001F098C;
extern unsigned int D_00217290[];
extern unsigned char D_001D90AC;

extern unsigned int *func_123450(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_122E10(unsigned int signature, int type, void *header);
extern void func_1232F8(void *first, void *second);
extern char *func_123410(int type);
extern int func_123678(char *rec);
extern void func_08DE78(void);
extern void func_094CF8(void);
extern void func_094D30(int a, int b, int c);
extern void func_092E58(void);
extern void func_092E70(int value);
extern void func_09C900(void);
extern void func_09C928(int first, int second);
extern void func_032068(void);
extern void func_0320B0(int value);
extern int func_026628(unsigned int level);
extern int func_123770(void);
extern int func_017780(void);
extern void func_016EA0(void);
extern void func_079B58(void);
extern float func_0168C0(int value);
extern void func_0130F0(float value);
extern void func_018310(void);
extern void func_032AE0(void);
extern void func_029D10(void);
extern void func_079CB0(void);
extern int func_124188(char *asset, int mode);
extern char *func_122DC8(int type, void *lists);
extern char *func_122D90(char *asset);
extern void func_0025C0(void);
extern void func_123768(void);
extern void func_018340(void);

void func_016ED8(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_123450(0xAA32989D, 4);
    b = func_122E10(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_1232F8(a, b + 0x30);
        D_001D91D0 = a[1] & 0xFFFFFF;
        D_001D91D4 = a + 2;
    } else {
        D_001D91D0 = 0;
        D_001D91D4 = 0;
    }
    D_001D90A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_00217270[i] = 0xFFFFFFFF;
    }
    func_123678(func_123410(2));
    func_08DE78();
    func_094CF8();
    func_094D30(0x200, 0x100000, 0x10000);
    func_092E58();
    func_092E70(0x40000);
    func_09C900();
    if (D_002043F0 == 8) {
        func_09C928(0x27, 0x1000);
    } else if (D_002043F0 == 10) {
        func_09C928(0x35, 0x1000);
    } else {
        func_09C928(0x40, 0x1000);
    }
    func_032068();
    func_0320B0(0x200);
    func_026628(D_002043F0);
    if (func_123770() != 0) {
        func_017780();
        func_016EA0();
        D_001DFF6C = 1;
        func_079B58();
        func_0130F0(func_0168C0(D_002043F0));
        func_018310();
        func_032AE0();
        func_029D10();
        func_079CB0();
        D_001DFF6C = 0;
    }
    r = func_123410(0);
    if (r != 0) {
        D_001D90A4 = func_124188(r, 1);
    } else {
        D_001D90A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_122DC8(1, D_001F098C);
    if (e != 0) {
        unsigned int *slot = D_00217290;
        do {
            *slot = func_124188(e, 1);
            n++;
            e = func_122D90(e);
            slot++;
        } while (e != 0);
    }
    D_001D90AC = n;
    func_0025C0();
    ((void (*)(const char *config))func_123768)(config);
    func_018340();
}
