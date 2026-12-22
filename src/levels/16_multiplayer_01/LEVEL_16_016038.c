/* RAC5 role
 * Symbol: func_016038
 * Name: InitLevelSubsystems
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: medium
 * Behavior: Runs the start-up sequence of a level: registers the data of two
 *   signed assets and records the bank's size and table, empties the eight
 *   entries of D_001DE7F0, and calls the initialisers of the subsystems with
 *   fixed sizes, one of which depends on whether the current level number is
 *   8, 10 or another. When the asset loader succeeds it builds the level data
 *   while the flag D_001A419C is set, then stores one handle per asset of type
 *   1 in D_001DE810 with their count in D_0019AD34.
 * Evidence: func_1072E8 and func_106D00 find assets by signature and type,
 *   func_107190 registers a sound signature table, and func_106CB8 with
 *   func_106C80 walk the assets of one type. The caller in the main level
 *   routine passes the address of a member at 0x4A8 that is only forwarded to
 *   func_107600, which is empty here; the subsystems behind most initialisers
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x016038; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x016038 */
typedef struct {
    int a_00;
    unsigned int size_04;
    int data_08[1];
} Bank;

extern int D_001D04A0;
extern unsigned int D_0019AE58;
extern int *D_0019AE5C;
extern unsigned int D_0019AD30;
extern unsigned int D_0019AD2C;
extern unsigned int D_001DE7F0[8];
extern unsigned int D_001DE810[];
extern unsigned char D_0019AD34;
extern unsigned char D_001A419C;
extern void *D_001B499C;

extern void *func_1072E8(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_106D00(unsigned int signature, int type, void *header);
extern void func_107190(void *first, void *second);
extern void *func_1072A8(int type);
extern int func_107510(void *rec);
extern void func_082978(void);
extern void func_088FB8(void);
extern void func_088FF0(int a, int b, int c);
extern void func_0872E8(void);
extern void func_087300(int value);
extern void func_08E930(void);
extern void func_08E958(int first, int second);
extern void func_0319D8(void);
extern void func_031A20(int value);
extern void func_113060(void);
extern void func_113020(void);
extern int func_025100(unsigned int index);
extern int func_107608(void);
extern int func_016830(void);
extern void func_016000(void);
extern void func_070058(void);
extern float func_015A38(int value);
extern void func_012AD8(float value);
extern void func_017440(void);
extern void func_032450(void);
extern void func_0288F0(void);
extern void func_0701B0(void);
extern int func_108030(void *asset, int mode);
extern void *func_106CB8(int type, void *lists);
extern void *func_106C80(void *asset);
extern void func_0021B8(void);
extern void func_107600(void);
extern void func_017470(void);

void func_016038(void *arg)
{
    char *bank;
    char *second;
    void *asset;
    void *first;
    unsigned int i;
    int count;

    bank = func_1072E8(0xAA32989D, 4);
    second = func_106D00(0xAA32989E, 4, GetBufferCachePtr());
    if (bank != 0 && second != 0) {
        bank += 0xC0;
        func_107190(bank, second + 0xC0);
        D_0019AE58 = ((Bank *)bank)->size_04 & 0xFFFFFF;
        D_0019AE5C = ((Bank *)bank)->data_08;
    } else {
        D_0019AE58 = 0;
        D_0019AE5C = 0;
    }
    D_0019AD30 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001DE7F0[i] = 0xFFFFFFFF;
    }
    func_107510(func_1072A8(2));
    func_082978();
    func_088FB8();
    func_088FF0(0x200, 0x100000, 0x10000);
    func_0872E8();
    func_087300(0x40000);
    func_08E930();
    if (D_001D04A0 == 8) {
        func_08E958(0x27, 0x1000);
    } else if (D_001D04A0 == 10) {
        func_08E958(0x35, 0x1000);
    } else {
        func_08E958(0x40, 0x1000);
    }
    func_0319D8();
    func_031A20(0x200);
    func_113060();
    func_113020();
    func_025100(D_001D04A0);
    if (func_107608() != 0) {
        func_016830();
        func_016000();
        D_001A419C = 1;
        func_070058();
        func_012AD8(func_015A38(D_001D04A0));
        func_017440();
        func_032450();
        func_0288F0();
        func_0701B0();
        D_001A419C = 0;
    }
    first = func_1072A8(0);
    if (first != 0) {
        D_0019AD2C = func_108030(first, 1);
    } else {
        D_0019AD2C = 0xFFFFFFFF;
    }
    count = 0;
    for (asset = func_106CB8(1, D_001B499C); asset != 0; asset = func_106C80(asset)) {
        D_001DE810[count] = func_108030(asset, 1);
        count++;
    }
    D_0019AD34 = count;
    func_0021B8();
    ((void (*)(void *arg))func_107600)(arg);
    func_017470();
}
