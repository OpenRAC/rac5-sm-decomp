/* RAC5 role
 * Symbol: func_013FF0
 * Name: InitLevelSubsystems
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: medium
 * Behavior: Runs the start-up sequence of a level: registers the data of two
 *   signed assets and records the bank's size and table, empties the eight
 *   entries of D_00136170, and calls the initialisers of the subsystems with
 *   fixed sizes, one of which depends on whether the current level number is
 *   8, 10 or another. When the asset loader succeeds it builds the level data
 *   while the flag D_0010687C is set, then stores one handle per asset of type
 *   1 in D_00136190 with their count in D_000FD41C.
 * Evidence: func_0DF030 and func_0DEA48 find assets by signature and type,
 *   func_0DEED8 registers a sound signature table, and func_0DEA00 with
 *   func_0DE9C8 walk the assets of one type. The caller in the main level
 *   routine passes the address of a member at 0x4A8 that is only forwarded to
 *   func_0DF348, which is empty here; the subsystems behind most initialisers
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x013FF0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x013FF0 */
typedef struct {
    int a_00;
    unsigned int size_04;
    int data_08[1];
} Bank;

extern int D_00131510;
extern unsigned int D_000FD540;
extern int *D_000FD544;
extern unsigned int D_000FD418;
extern unsigned int D_000FD414;
extern unsigned int D_00136170[8];
extern unsigned int D_00136190[];
extern unsigned char D_000FD41C;
extern unsigned char D_0010687C;
extern void *D_0011707C;

extern void *func_0DF030(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_0DEA48(unsigned int signature, int type, void *header);
extern void func_0DEED8(void *first, void *second);
extern void *func_0DEFF0(int type);
extern int func_0DF258(void *rec);
extern void func_0701B0(void);
extern void func_076758(void);
extern void func_076790(int a, int b, int c);
extern void func_074B20(void);
extern void func_074B38(int value);
extern void func_079238(void);
extern void func_079260(int first, int second);
extern void func_02C068(void);
extern void func_02C0B0(int value);
extern void func_0E5BD0(void);
extern void func_0E5B90(void);
extern int func_021C78(unsigned int index);
extern int func_0DF350(void);
extern int func_014790(void);
extern void func_013FB8(void);
extern void func_05F048(void);
extern float func_0139F0(int value);
extern void func_012510(float value);
extern void func_0152F0(void);
extern void func_02CAE0(void);
extern void func_0253F8(void);
extern void func_05F1A0(void);
extern int func_0DFD78(void *asset, int mode);
extern void *func_0DEA00(int type, void *lists);
extern void *func_0DE9C8(void *asset);
extern void func_002178(void);
extern void func_0DF348(void);
extern void func_015320(void);

void func_013FF0(void *arg)
{
    char *bank;
    char *second;
    void *asset;
    void *first;
    unsigned int i;
    int count;

    bank = func_0DF030(0xAA32989D, 4);
    second = func_0DEA48(0xAA32989E, 4, GetBufferCachePtr());
    if (bank != 0 && second != 0) {
        bank += 0xC0;
        func_0DEED8(bank, second + 0xC0);
        D_000FD540 = ((Bank *)bank)->size_04 & 0xFFFFFF;
        D_000FD544 = ((Bank *)bank)->data_08;
    } else {
        D_000FD540 = 0;
        D_000FD544 = 0;
    }
    D_000FD418 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_00136170[i] = 0xFFFFFFFF;
    }
    func_0DF258(func_0DEFF0(2));
    func_0701B0();
    func_076758();
    func_076790(0x200, 0x100000, 0x10000);
    func_074B20();
    func_074B38(0x40000);
    func_079238();
    if (D_00131510 == 8) {
        func_079260(0x27, 0x1000);
    } else if (D_00131510 == 10) {
        func_079260(0x35, 0x1000);
    } else {
        func_079260(0x40, 0x1000);
    }
    func_02C068();
    func_02C0B0(0x200);
    func_0E5BD0();
    func_0E5B90();
    func_021C78(D_00131510);
    if (func_0DF350() != 0) {
        func_014790();
        func_013FB8();
        D_0010687C = 1;
        func_05F048();
        func_012510(func_0139F0(D_00131510));
        func_0152F0();
        func_02CAE0();
        func_0253F8();
        func_05F1A0();
        D_0010687C = 0;
    }
    first = func_0DEFF0(0);
    if (first != 0) {
        D_000FD414 = func_0DFD78(first, 1);
    } else {
        D_000FD414 = 0xFFFFFFFF;
    }
    count = 0;
    for (asset = func_0DEA00(1, D_0011707C); asset != 0; asset = func_0DE9C8(asset)) {
        D_00136190[count] = func_0DFD78(asset, 1);
        count++;
    }
    D_000FD41C = count;
    func_002178();
    ((void (*)(void *arg))func_0DF348)(arg);
    func_015320();
}
