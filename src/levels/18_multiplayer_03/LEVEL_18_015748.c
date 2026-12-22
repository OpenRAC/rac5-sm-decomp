/* RAC5 role
 * Symbol: func_015748
 * Name: InitLevelSubsystems
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: medium
 * Behavior: Runs the start-up sequence of a level: registers the data of two
 *   signed assets and records the bank's size and table, empties the eight
 *   entries of D_001DEB70, and calls the initialisers of the subsystems with
 *   fixed sizes, one of which depends on whether the current level number is
 *   8, 10 or another. When the asset loader succeeds it builds the level data
 *   while the flag D_001A561C is set, then stores one handle per asset of type
 *   1 in D_001DEB90 with their count in D_0019C1B4.
 * Evidence: func_105F98 and func_1059B0 find assets by signature and type,
 *   func_105E40 registers a sound signature table, and func_105968 with
 *   func_105930 walk the assets of one type. The caller in the main level
 *   routine passes the address of a member at 0x4A8 that is only forwarded to
 *   func_1062B0, which is empty here; the subsystems behind most initialisers
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x015748; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x015748 */
typedef struct {
    int a_00;
    unsigned int size_04;
    int data_08[1];
} Bank;

extern int D_001D1A20;
extern unsigned int D_0019C2D8;
extern int *D_0019C2DC;
extern unsigned int D_0019C1B0;
extern unsigned int D_0019C1AC;
extern unsigned int D_001DEB70[8];
extern unsigned int D_001DEB90[];
extern unsigned char D_0019C1B4;
extern unsigned char D_001A561C;
extern void *D_001B5E1C;

extern void *func_105F98(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_1059B0(unsigned int signature, int type, void *header);
extern void func_105E40(void *first, void *second);
extern void *func_105F58(int type);
extern int func_1061C0(void *rec);
extern void func_0822C0(void);
extern void func_088900(void);
extern void func_088938(int a, int b, int c);
extern void func_086C30(void);
extern void func_086C48(int value);
extern void func_08D948(void);
extern void func_08D970(int first, int second);
extern void func_0302A8(void);
extern void func_0302F0(int value);
extern void func_111E18(void);
extern void func_111DD8(void);
extern int func_0246B0(unsigned int index);
extern int func_1062B8(void);
extern int func_015EF0(void);
extern void func_015710(void);
extern void func_06F708(void);
extern float func_015148(int value);
extern void func_012B48(float value);
extern void func_016B00(void);
extern void func_030D20(void);
extern void func_027EA0(void);
extern void func_06F860(void);
extern int func_106CE0(void *asset, int mode);
extern void *func_105968(int type, void *lists);
extern void *func_105930(void *asset);
extern void func_002228(void);
extern void func_1062B0(void);
extern void func_016B30(void);

void func_015748(void *arg)
{
    char *bank;
    char *second;
    void *asset;
    void *first;
    unsigned int i;
    int count;

    bank = func_105F98(0xAA32989D, 4);
    second = func_1059B0(0xAA32989E, 4, GetBufferCachePtr());
    if (bank != 0 && second != 0) {
        bank += 0xC0;
        func_105E40(bank, second + 0xC0);
        D_0019C2D8 = ((Bank *)bank)->size_04 & 0xFFFFFF;
        D_0019C2DC = ((Bank *)bank)->data_08;
    } else {
        D_0019C2D8 = 0;
        D_0019C2DC = 0;
    }
    D_0019C1B0 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001DEB70[i] = 0xFFFFFFFF;
    }
    func_1061C0(func_105F58(2));
    func_0822C0();
    func_088900();
    func_088938(0x200, 0x100000, 0x10000);
    func_086C30();
    func_086C48(0x40000);
    func_08D948();
    if (D_001D1A20 == 8) {
        func_08D970(0x27, 0x1000);
    } else if (D_001D1A20 == 10) {
        func_08D970(0x35, 0x1000);
    } else {
        func_08D970(0x40, 0x1000);
    }
    func_0302A8();
    func_0302F0(0x200);
    func_111E18();
    func_111DD8();
    func_0246B0(D_001D1A20);
    if (func_1062B8() != 0) {
        func_015EF0();
        func_015710();
        D_001A561C = 1;
        func_06F708();
        func_012B48(func_015148(D_001D1A20));
        func_016B00();
        func_030D20();
        func_027EA0();
        func_06F860();
        D_001A561C = 0;
    }
    first = func_105F58(0);
    if (first != 0) {
        D_0019C1AC = func_106CE0(first, 1);
    } else {
        D_0019C1AC = 0xFFFFFFFF;
    }
    count = 0;
    for (asset = func_105968(1, D_001B5E1C); asset != 0; asset = func_105930(asset)) {
        D_001DEB90[count] = func_106CE0(asset, 1);
        count++;
    }
    D_0019C1B4 = count;
    func_002228();
    ((void (*)(void *arg))func_1062B0)(arg);
    func_016B30();
}
