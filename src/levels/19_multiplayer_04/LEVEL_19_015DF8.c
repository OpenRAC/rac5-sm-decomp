/* RAC5 role
 * Symbol: func_015DF8
 * Name: InitLevelSubsystems
 * Kind: descriptive
 * Subsystem: Level start-up
 * Confidence: medium
 * Behavior: Runs the start-up sequence of a level: registers the data of two
 *   signed assets and records the bank's size and table, empties the eight
 *   entries of D_001DE970, and calls the initialisers of the subsystems with
 *   fixed sizes, one of which depends on whether the current level number is
 *   8, 10 or another. When the asset loader succeeds it builds the level data
 *   while the flag D_001A531C is set, then stores one handle per asset of type
 *   1 in D_001DE990 with their count in D_0019BEB4.
 * Evidence: func_107988 and func_1073A0 find assets by signature and type,
 *   func_107830 registers a sound signature table, and func_107358 with
 *   func_107320 walk the assets of one type. The caller in the main level
 *   routine passes the address of a member at 0x4A8 that is only forwarded to
 *   func_107CA0, which is empty here; the subsystems behind most initialisers
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x015DF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x015DF8 */
typedef struct {
    int a_00;
    unsigned int size_04;
    int data_08[1];
} Bank;

extern int D_001D16A0;
extern unsigned int D_0019BFD8;
extern int *D_0019BFDC;
extern unsigned int D_0019BEB0;
extern unsigned int D_0019BEAC;
extern unsigned int D_001DE970[8];
extern unsigned int D_001DE990[];
extern unsigned char D_0019BEB4;
extern unsigned char D_001A531C;
extern void *D_001B5B1C;

extern void *func_107988(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_1073A0(unsigned int signature, int type, void *header);
extern void func_107830(void *first, void *second);
extern void *func_107948(int type);
extern int func_107BB0(void *rec);
extern void func_082E28(void);
extern void func_089468(void);
extern void func_0894A0(int a, int b, int c);
extern void func_087798(void);
extern void func_0877B0(int value);
extern void func_08E1C8(void);
extern void func_08E1F0(int first, int second);
extern void func_030D68(void);
extern void func_030DB0(int value);
extern void func_113808(void);
extern void func_1137C8(void);
extern int func_024CA8(unsigned int index);
extern int func_107CA8(void);
extern int func_0165A0(void);
extern void func_015DC0(void);
extern void func_0701A0(void);
extern float func_0157F8(int value);
extern void func_012AD8(float value);
extern void func_0171B0(void);
extern void func_0317E0(void);
extern void func_028698(void);
extern void func_0702F8(void);
extern int func_1086D0(void *asset, int mode);
extern void *func_107358(int type, void *lists);
extern void *func_107320(void *asset);
extern void func_0021B8(void);
extern void func_107CA0(void);
extern void func_0171E0(void);

void func_015DF8(void *arg)
{
    char *bank;
    char *second;
    void *asset;
    void *first;
    unsigned int i;
    int count;

    bank = func_107988(0xAA32989D, 4);
    second = func_1073A0(0xAA32989E, 4, GetBufferCachePtr());
    if (bank != 0 && second != 0) {
        bank += 0xC0;
        func_107830(bank, second + 0xC0);
        D_0019BFD8 = ((Bank *)bank)->size_04 & 0xFFFFFF;
        D_0019BFDC = ((Bank *)bank)->data_08;
    } else {
        D_0019BFD8 = 0;
        D_0019BFDC = 0;
    }
    D_0019BEB0 = 0xFFFFFFFF;
    for (i = 0; i < 8; i++) {
        D_001DE970[i] = 0xFFFFFFFF;
    }
    func_107BB0(func_107948(2));
    func_082E28();
    func_089468();
    func_0894A0(0x200, 0x100000, 0x10000);
    func_087798();
    func_0877B0(0x40000);
    func_08E1C8();
    if (D_001D16A0 == 8) {
        func_08E1F0(0x27, 0x1000);
    } else if (D_001D16A0 == 10) {
        func_08E1F0(0x35, 0x1000);
    } else {
        func_08E1F0(0x40, 0x1000);
    }
    func_030D68();
    func_030DB0(0x200);
    func_113808();
    func_1137C8();
    func_024CA8(D_001D16A0);
    if (func_107CA8() != 0) {
        func_0165A0();
        func_015DC0();
        D_001A531C = 1;
        func_0701A0();
        func_012AD8(func_0157F8(D_001D16A0));
        func_0171B0();
        func_0317E0();
        func_028698();
        func_0702F8();
        D_001A531C = 0;
    }
    first = func_107948(0);
    if (first != 0) {
        D_0019BEAC = func_1086D0(first, 1);
    } else {
        D_0019BEAC = 0xFFFFFFFF;
    }
    count = 0;
    for (asset = func_107358(1, D_001B5B1C); asset != 0; asset = func_107320(asset)) {
        D_001DE990[count] = func_1086D0(asset, 1);
        count++;
    }
    D_0019BEB4 = count;
    func_0021B8();
    ((void (*)(void *arg))func_107CA0)(arg);
    func_0171E0();
}
