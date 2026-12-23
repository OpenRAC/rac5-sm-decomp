/* RAC5 role
 * Symbol: func_01A038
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
 *   ANIM_Init (func_08BDD8) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_00246CA8. The
 *   callee func_0181D8 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x01A038; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x01A038 */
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

extern unsigned char *D_00246CA8;
extern int D_0022F4F0;
extern const char D_0022F4F8[];
extern unsigned char D_00246CAC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_002082AC;
extern const LoadList5 D_00220C30;
extern const LoadList6 D_00220C58;
extern const LoadList5 D_00220C88;
extern const LoadList5 D_00220CB0;
extern const LoadList5 D_00220CD8;
extern const LoadList5 D_00220D00;
extern const LoadList4 D_00220D28;
extern const LoadList6 D_00220D48;
extern const LoadList3 D_00220D78;
extern const LoadList5 D_00220D90;
extern const LoadList1 D_00220DE8;
extern const LoadList1 D_00220DF0;
extern const LoadList4 D_00220DC0;
extern const LoadList1 D_00220DE0;
extern const LoadList1 D_00220DB8;

extern void func_135BE8(unsigned int address);
extern int func_1378C0(MatrixSetup *setup);
extern int func_1369F0(int address);
extern void func_0A2F30(int size);
extern void func_02F8D0(void);
extern int func_02F900(int skin, int restore);
extern int func_12D3C8(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_01A000(int status);
extern int func_0895E8(void);
extern int func_08A398(int callback_address);
extern void func_0A1D88(void);
extern void func_018810(void);
extern void func_037E08(void);
extern void func_02A450(void);
extern void func_01AA58(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011D00(void);
extern void func_02C450(void);
extern void func_011E68(void);
extern void func_08BDD8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_091198(void);
extern void func_091ED8(void);
extern void func_095D20(void);
extern void func_08E6D0(void);
extern int func_12E908(unsigned int key);
extern void func_091CA0(void);
extern int func_02FA88(void);
extern void func_018058(void);
extern void func_0181D8(const char *config);
extern void func_017F00(void);
extern void func_01AEA0(void);
extern void func_08C0F0(void);
extern void func_02A278(void);
extern void func_0A2F90(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_01A038(void);
}

int func_01A038(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_0022F4F8;

    func_135BE8((unsigned int)(D_00246CA8 + 0x14FC0));
    func_1378C0((MatrixSetup *)(D_00246CA8 + 0x150BC));
    func_1369F0((int)(D_00246CA8 + 0x150BC));
    func_0A2F30(0x20000);
    func_02F8D0();
    if (!D_00246CAC)
        func_02F900(D_002082AC->skin, 0);
    if (!func_12D3C8(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_00246CAC)
        func_02F900(D_002082AC->skin, 0);
    level_kind = D_0022F4F0;
    func_0895E8();
    func_08A398((int)func_01A000);
    func_0A1D88();
    func_018810();
    func_037E08();
    func_02A450();
    func_01AA58();
    func_000BB8();
    func_002570();
    func_011D00();
    func_02C450();
    func_011E68();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_00220C30;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_00220C58;
        func_08BDD8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00220C88;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00220CB0;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00220CD8;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00220D00;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_00220D28;
        func_08BDD8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_00220D48;
        func_08BDD8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_00220D78;
        func_08BDD8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00220D90;
        func_08BDD8(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00220DB8;
        func_08BDD8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00220DC0;
        func_08BDD8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00220DE0;
        func_08BDD8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00220DF0;
        func_08BDD8(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00220DE8;
        func_08BDD8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00220DE8;
        func_08BDD8(list.entries, 1);
        break;
    }
    }

    func_091198();
    func_091ED8();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_095D20();
    func_08E6D0();
    func_12E908(0x41);
    func_091CA0();
    func_02FA88();
    func_018058();
    func_0181D8(D_0022F4F8);
    func_017F00();
    func_01AEA0();
    func_08C0F0();
    int current_kind = D_0022F4F0;
    D_00246CA8[0x74] = 0;
    *(int *)(D_00246CA8 + 0x8) = current_kind;
    *(int *)(D_00246CA8 + 0x18) = 2;
    func_02A278();
    func_0A2F90();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
