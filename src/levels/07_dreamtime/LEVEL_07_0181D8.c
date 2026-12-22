/* RAC5 role
 * Symbol: func_0181D8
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
 * Evidence: func_09A428 and func_09A460 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_12D360 registers sound signature
 *   fix-ups, and func_12CE30 and func_12CDF8 walk the wad assets of one type.
 *   D_0022F4F0 is tested against single level numbers. The purpose of the
 *   handles in D_00245410 is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0181D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0181D8 */
extern unsigned int D_002036D0;
extern void *D_002036D4;
extern unsigned int D_002035A8;
extern unsigned int D_002453F0[8];
extern int D_0022F4F0;
extern unsigned int D_002035A4;
extern unsigned char D_0020A46C;
extern void *D_0021B18C;
extern unsigned int D_00245410[];
extern unsigned char D_002035AC;

extern unsigned int *func_12D4B8(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_12CE78(unsigned int signature, int type, void *header);
extern void func_12D360(void *first, void *second);
extern char *func_12D478(int type);
extern int func_12D6E0(char *rec);
extern void func_0935A8(void);
extern void func_09A428(void);
extern void func_09A460(int a, int b, int c);
extern void func_098588(void);
extern void func_0985A0(int value);
extern void func_0A1628(void);
extern void func_0A1650(int first, int second);
extern void func_035D90(void);
extern void func_035DD8(int value);
extern int func_027980(unsigned int level);
extern int func_12D7D8(void);
extern int func_018A80(void);
extern void func_0181A0(void);
extern void func_07F240(void);
extern float func_017BC0(int value);
extern void func_0130F0(float value);
extern void func_019610(void);
extern void func_036808(void);
extern void func_02B1E8(void);
extern void func_07F398(void);
extern int func_12E1F0(char *asset, int mode);
extern char *func_12CE30(int type, void *lists);
extern char *func_12CDF8(char *asset);
extern void func_0025C0(void);
extern void func_12D7D0(void);
extern void func_019640(void);

void func_0181D8(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_12D4B8(0xAA32989D, 4);
    b = func_12CE78(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_12D360(a, b + 0x30);
        D_002036D0 = a[1] & 0xFFFFFF;
        D_002036D4 = a + 2;
    } else {
        D_002036D0 = 0;
        D_002036D4 = 0;
    }
    D_002035A8 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_002453F0[i] = 0xFFFFFFFF;
    }
    func_12D6E0(func_12D478(2));
    func_0935A8();
    func_09A428();
    func_09A460(0x200, 0x100000, 0x10000);
    func_098588();
    func_0985A0(0x40000);
    func_0A1628();
    if (D_0022F4F0 == 8) {
        func_0A1650(0x27, 0x1000);
    } else if (D_0022F4F0 == 10) {
        func_0A1650(0x35, 0x1000);
    } else {
        func_0A1650(0x40, 0x1000);
    }
    func_035D90();
    func_035DD8(0x200);
    func_027980(D_0022F4F0);
    if (func_12D7D8() != 0) {
        func_018A80();
        func_0181A0();
        D_0020A46C = 1;
        func_07F240();
        func_0130F0(func_017BC0(D_0022F4F0));
        func_019610();
        func_036808();
        func_02B1E8();
        func_07F398();
        D_0020A46C = 0;
    }
    r = func_12D478(0);
    if (r != 0) {
        D_002035A4 = func_12E1F0(r, 1);
    } else {
        D_002035A4 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_12CE30(1, D_0021B18C);
    if (e != 0) {
        unsigned int *slot = D_00245410;
        do {
            *slot = func_12E1F0(e, 1);
            n++;
            e = func_12CDF8(e);
            slot++;
        } while (e != 0);
    }
    D_002035AC = n;
    func_0025C0();
    ((void (*)(const char *config))func_12D7D0)(config);
    func_019640();
}
