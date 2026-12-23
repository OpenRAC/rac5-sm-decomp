/* RAC5 role
 * Symbol: func_0195A0
 * Name: InitLevel
 * Kind: descriptive
 * Subsystem: Level / Startup
 * Confidence: medium
 * Behavior: Starts a level. It sets up three areas of the level work block,
 *   selects the stream bank of the saved skin, checks the level data file and
 *   resets the global wad flags and a 2 MB buffer cache. It then runs the
 *   setup calls of the game systems, creates the animation cursor pools with a
 *   list of sizes chosen by the level kind, starts the render effects, sound
 *   and draw systems, loads the level data, writes the current level kind and
 *   state 2 into the work block and releases the cache and the transition
 *   bank. Returns 1, or 0 when the data check failed.
 * Evidence: Named callees: GlobalWad_ResetLoadedFlags, AllocateBufferCache,
 *   ANIM_Init (func_08D010) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_0024BBA8. The
 *   callee func_017788 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0195A0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0195A0 */
extern "C" {
typedef struct {
    unsigned int entry_size;
    unsigned int entry_count;
} LoadRecord;

typedef struct { LoadRecord entries[1]; } LoadList1;
typedef struct { LoadRecord entries[3]; } LoadList3;
typedef struct { LoadRecord entries[4]; } LoadList4;
typedef struct { LoadRecord entries[5]; } LoadList5;
typedef struct { LoadRecord entries[6]; } LoadList6;

typedef struct MatrixSetup MatrixSetup;

extern unsigned char *D_0024BBA8;
extern int D_00234170;
extern const char D_00234178[];
extern unsigned char D_0024BBAC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_0020D12C;
extern const LoadList5 D_002258B0;
extern const LoadList6 D_002258D8;
extern const LoadList5 D_00225908;
extern const LoadList5 D_00225930;
extern const LoadList5 D_00225958;
extern const LoadList5 D_00225980;
extern const LoadList4 D_002259A8;
extern const LoadList6 D_002259C8;
extern const LoadList3 D_002259F8;
extern const LoadList5 D_00225A10;
extern const LoadList1 D_00225A68;
extern const LoadList1 D_00225A70;
extern const LoadList4 D_00225A40;
extern const LoadList1 D_00225A60;
extern const LoadList1 D_00225A38;

extern void func_13F068(unsigned int address);
extern int func_140D40(MatrixSetup *setup);
extern int func_13FE70(int address);
extern void func_0A6140(int size);
extern void func_02F238(void);
extern int func_02F268(int skin, int restore);
extern int func_136848(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_019568(int status);
extern int func_08A7B0(void);
extern int func_08B5D0(int callback_address);
extern void func_0A4FC0(void);
extern void func_017DC0(void);
extern void func_038F20(void);
extern void func_029BB8(void);
extern void func_01A038(void);
extern void func_0009C0(void);
extern void func_002378(void);
extern void func_011B18(void);
extern void func_02BDB8(void);
extern void func_011C80(void);
extern void func_08D010(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_092408(void);
extern void func_093148(void);
extern void func_096F90(void);
extern void func_08F940(void);
extern int func_137D88(unsigned int key);
extern void func_092F10(void);
extern int func_02F3F0(void);
extern void func_017608(void);
extern void func_017788(const char *config);
extern void func_0174B0(void);
extern void func_01A460(void);
extern void func_08D328(void);
extern void func_0299E0(void);
extern void func_0A61A0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_0195A0(void);
}

int func_0195A0(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_00234178;

    func_13F068((unsigned int)(D_0024BBA8 + 0x14FC0));
    func_140D40((MatrixSetup *)(D_0024BBA8 + 0x150BC));
    func_13FE70((int)(D_0024BBA8 + 0x150BC));
    func_0A6140(0x20000);
    func_02F238();
    if (!D_0024BBAC)
        func_02F268(D_0020D12C->skin, 0);
    if (!func_136848(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0024BBAC)
        func_02F268(D_0020D12C->skin, 0);
    level_kind = D_00234170;
    func_08A7B0();
    func_08B5D0((int)func_019568);
    func_0A4FC0();
    func_017DC0();
    func_038F20();
    func_029BB8();
    func_01A038();
    func_0009C0();
    func_002378();
    func_011B18();
    func_02BDB8();
    func_011C80();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_002258B0;
        func_08D010(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_002258D8;
        func_08D010(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00225908;
        func_08D010(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00225930;
        func_08D010(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00225958;
        func_08D010(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00225980;
        func_08D010(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_002259A8;
        func_08D010(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_002259C8;
        func_08D010(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_002259F8;
        func_08D010(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00225A10;
        func_08D010(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00225A38;
        func_08D010(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00225A40;
        func_08D010(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00225A60;
        func_08D010(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00225A70;
        func_08D010(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00225A68;
        func_08D010(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00225A68;
        func_08D010(list.entries, 1);
        break;
    }
    }

    func_092408();
    func_093148();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_096F90();
    func_08F940();
    func_137D88(0x41);
    func_092F10();
    func_02F3F0();
    func_017608();
    func_017788(D_00234178);
    func_0174B0();
    func_01A460();
    func_08D328();
    int current_kind = D_00234170;
    D_0024BBA8[0x74] = 0;
    *(int *)(D_0024BBA8 + 0x8) = current_kind;
    *(int *)(D_0024BBA8 + 0x18) = 2;
    func_0299E0();
    func_0A61A0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
