/* RAC5 role
 * Symbol: func_016738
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
 * Evidence: func_0913A0 and func_0913D8 are the named DRAW_Init and
 *   DRAW_ReserveMemory routines, func_11FE60 registers sound signature
 *   fix-ups, and func_11F930 and func_11F8F8 walk the wad assets of one type.
 *   D_001EB570 is tested against single level numbers. The purpose of the
 *   handles in D_001FBA10 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x016738; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x016738 */
extern unsigned int D_001C0050;
extern void *D_001C0054;
extern unsigned int D_001BFF28;
extern unsigned int D_001FB9F0[8];
extern int D_001EB570;
extern unsigned int D_001BFF24;
extern unsigned char D_001C6DEC;
extern void *D_001D7B0C;
extern unsigned int D_001FBA10[];
extern unsigned char D_001BFF2C;

extern unsigned int *func_11FFB8(unsigned int signature, int type);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned int *func_11F978(unsigned int signature, int type, void *header);
extern void func_11FE60(void *first, void *second);
extern char *func_11FF78(int type);
extern int func_1201E0(char *rec);
extern void func_08A520(void);
extern void func_0913A0(void);
extern void func_0913D8(int a, int b, int c);
extern void func_08F500(void);
extern void func_08F518(int value);
extern void func_098EC8(void);
extern void func_098EF0(int first, int second);
extern void func_02EC00(void);
extern void func_02EC48(int value);
extern int func_024F50(unsigned int level);
extern int func_1202D8(void);
extern int func_016F58(void);
extern void func_016700(void);
extern void func_0777B8(void);
extern float func_016120(int value);
extern void func_012D58(float value);
extern void func_017AB8(void);
extern void func_02F678(void);
extern void func_0283E8(void);
extern void func_077910(void);
extern int func_120CF0(char *asset, int mode);
extern char *func_11F930(int type, void *lists);
extern char *func_11F8F8(char *asset);
extern void func_0023C8(void);
extern void func_1202D0(void);
extern void func_017AE8(void);

void func_016738(const char *config)
{
    unsigned int *a;
    unsigned int *b;
    char *r;
    char *e;
    unsigned int i;
    int n;

    a = func_11FFB8(0xAA32989D, 4);
    b = func_11F978(0xAA32989E, 4, GetBufferCachePtr__Fv());
    if (a != 0 && b != 0) {
        a += 0x30;
        func_11FE60(a, b + 0x30);
        D_001C0050 = a[1] & 0xFFFFFF;
        D_001C0054 = a + 2;
    } else {
        D_001C0050 = 0;
        D_001C0054 = 0;
    }
    D_001BFF28 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001FB9F0[i] = 0xFFFFFFFF;
    }
    func_1201E0(func_11FF78(2));
    func_08A520();
    func_0913A0();
    func_0913D8(0x200, 0x100000, 0x10000);
    func_08F500();
    func_08F518(0x40000);
    func_098EC8();
    if (D_001EB570 == 8) {
        func_098EF0(0x27, 0x1000);
    } else if (D_001EB570 == 10) {
        func_098EF0(0x35, 0x1000);
    } else {
        func_098EF0(0x40, 0x1000);
    }
    func_02EC00();
    func_02EC48(0x200);
    func_024F50(D_001EB570);
    if (func_1202D8() != 0) {
        func_016F58();
        func_016700();
        D_001C6DEC = 1;
        func_0777B8();
        func_012D58(func_016120(D_001EB570));
        func_017AB8();
        func_02F678();
        func_0283E8();
        func_077910();
        D_001C6DEC = 0;
    }
    r = func_11FF78(0);
    if (r != 0) {
        D_001BFF24 = func_120CF0(r, 1);
    } else {
        D_001BFF24 = 0xFFFFFFFF;
    }
    n = 0;
    e = func_11F930(1, D_001D7B0C);
    if (e != 0) {
        unsigned int *slot = D_001FBA10;
        do {
            *slot = func_120CF0(e, 1);
            n++;
            e = func_11F8F8(e);
            slot++;
        } while (e != 0);
    }
    D_001BFF2C = n;
    func_0023C8();
    ((void (*)(const char *config))func_1202D0)(config);
    func_017AE8();
}
