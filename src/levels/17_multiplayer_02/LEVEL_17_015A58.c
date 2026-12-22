/* RAC5 role
 * Symbol: func_015A58
 * Name: InitLevelSubsystems
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: medium
 * Behavior: Runs the start-up sequence of a level: registers the data of two
 *   signed assets and records the bank's size and table, empties the eight
 *   entries of D_001CFAF0, and calls the initialisers of the subsystems with
 *   fixed sizes, one of which depends on whether the current level number is
 *   8, 10 or another. When the asset loader succeeds it builds the level data
 *   while the flag D_0019779C is set, then stores one handle per asset of type
 *   1 in D_001CFB10 with their count in D_0018E334.
 * Evidence: func_106860 and func_106278 find assets by signature and type,
 *   func_106708 registers a sound signature table, and func_106230 with
 *   func_1061F8 walk the assets of one type. The caller in the main level
 *   routine passes the address of a member at 0x4A8 that is only forwarded to
 *   func_106B78, which is empty here; the subsystems behind most initialisers
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x015A58; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x015A58 */
typedef struct {
    int a_00;
    unsigned int size_04;
    int data_08[1];
} Bank;

extern int D_001C3920;
extern unsigned int D_0018E458;
extern int *D_0018E45C;
extern unsigned int D_0018E330;
extern unsigned int D_0018E32C;
extern unsigned int D_001CFAF0[8];
extern unsigned int D_001CFB10[];
extern unsigned char D_0018E334;
extern unsigned char D_0019779C;
extern void *D_001A7F9C;

extern void *func_106860(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_106278(unsigned int signature, int type, void *header);
extern void func_106708(void *first, void *second);
extern void *func_106820(int type);
extern int func_106A88(void *rec);
extern void func_0833B8(void);
extern void func_0899F8(void);
extern void func_089A30(int a, int b, int c);
extern void func_087D28(void);
extern void func_087D40(int value);
extern void func_08DE28(void);
extern void func_08DE50(int first, int second);
extern void func_031320(void);
extern void func_031368(int value);
extern void func_1127F0(void);
extern void func_1127B0(void);
extern int func_024A80(unsigned int index);
extern int func_106B80(void);
extern int func_016250(void);
extern void func_015A20(void);
extern void func_070788(void);
extern float func_015458(int value);
extern void func_012AD8(float value);
extern void func_016E60(void);
extern void func_031D98(void);
extern void func_028270(void);
extern void func_0708E0(void);
extern int func_1075A8(void *asset, int mode);
extern void *func_106230(int type, void *lists);
extern void *func_1061F8(void *asset);
extern void func_0021B8(void);
extern void func_106B78(void);
extern void func_016E90(void);

void func_015A58(void *arg)
{
    char *bank;
    char *second;
    void *asset;
    void *first;
    unsigned int i;
    int count;

    bank = func_106860(0xAA32989D, 4);
    second = func_106278(0xAA32989E, 4, GetBufferCachePtr());
    if (bank != 0 && second != 0) {
        bank += 0xC0;
        func_106708(bank, second + 0xC0);
        D_0018E458 = ((Bank *)bank)->size_04 & 0xFFFFFF;
        D_0018E45C = ((Bank *)bank)->data_08;
    } else {
        D_0018E458 = 0;
        D_0018E45C = 0;
    }
    D_0018E330 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001CFAF0[i] = 0xFFFFFFFF;
    }
    func_106A88(func_106820(2));
    func_0833B8();
    func_0899F8();
    func_089A30(0x200, 0x100000, 0x10000);
    func_087D28();
    func_087D40(0x40000);
    func_08DE28();
    if (D_001C3920 == 8) {
        func_08DE50(0x27, 0x1000);
    } else if (D_001C3920 == 10) {
        func_08DE50(0x35, 0x1000);
    } else {
        func_08DE50(0x40, 0x1000);
    }
    func_031320();
    func_031368(0x200);
    func_1127F0();
    func_1127B0();
    func_024A80(D_001C3920);
    if (func_106B80() != 0) {
        func_016250();
        func_015A20();
        D_0019779C = 1;
        func_070788();
        func_012AD8(func_015458(D_001C3920));
        func_016E60();
        func_031D98();
        func_028270();
        func_0708E0();
        D_0019779C = 0;
    }
    first = func_106820(0);
    if (first != 0) {
        D_0018E32C = func_1075A8(first, 1);
    } else {
        D_0018E32C = 0xFFFFFFFF;
    }
    count = 0;
    for (asset = func_106230(1, D_001A7F9C); asset != 0; asset = func_1061F8(asset)) {
        D_001CFB10[count] = func_1075A8(asset, 1);
        count++;
    }
    D_0018E334 = count;
    func_0021B8();
    ((void (*)(void *arg))func_106B78)(arg);
    func_016E90();
}
