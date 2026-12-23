/* RAC5 role
 * Symbol: func_016038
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
 *   ANIM_Init (func_07B120) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_00182FA8. The
 *   callee func_0147B8 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x016038; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x016038 */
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

extern unsigned char *D_00182FA8;
extern int D_00177C70;
extern const char D_00177C78[];
extern unsigned char D_00182FAC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_0015332C;
extern const LoadList5 D_001693B0;
extern const LoadList6 D_001693D8;
extern const LoadList5 D_00169408;
extern const LoadList5 D_00169430;
extern const LoadList5 D_00169458;
extern const LoadList5 D_00169480;
extern const LoadList4 D_001694A8;
extern const LoadList6 D_001694C8;
extern const LoadList3 D_001694F8;
extern const LoadList5 D_00169510;
extern const LoadList1 D_00169568;
extern const LoadList1 D_00169570;
extern const LoadList4 D_00169540;
extern const LoadList1 D_00169560;
extern const LoadList1 D_00169538;

extern void func_10A0B8(unsigned int address);
extern int func_10BD90(MatrixSetup *setup);
extern int func_10AEC0(int address);
extern void func_08F540(int size);
extern void func_029940(void);
extern int func_029970(int skin, int restore);
extern int func_100FB8(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_016000(int status);
extern int func_078930(void);
extern int func_0796E0(int callback_address);
extern void func_08E428(void);
extern void func_014DF0(void);
extern void func_02D828(void);
extern void func_0246A8(void);
extern void func_016A58(void);
extern void func_0009C0(void);
extern void func_0022E0(void);
extern void func_0118E0(void);
extern void func_0266A8(void);
extern void func_0119F8(void);
extern void func_07B120(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_0800E0(void);
extern void func_080E20(void);
extern void func_084C68(void);
extern void func_07D858(void);
extern int func_1024F8(unsigned int key);
extern void func_080BE8(void);
extern int func_029AF8(void);
extern void func_014638(void);
extern void func_0147B8(const char *config);
extern void func_0144E0(void);
extern void func_016DF8(void);
extern void func_07B438(void);
extern void func_0244D0(void);
extern void func_08F5A0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_016038(void);
}

int func_016038(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_00177C78;

    func_10A0B8((unsigned int)(D_00182FA8 + 0x14FC0));
    func_10BD90((MatrixSetup *)(D_00182FA8 + 0x150BC));
    func_10AEC0((int)(D_00182FA8 + 0x150BC));
    func_08F540(0x20000);
    func_029940();
    if (!D_00182FAC)
        func_029970(D_0015332C->skin, 0);
    if (!func_100FB8(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_00182FAC)
        func_029970(D_0015332C->skin, 0);
    level_kind = D_00177C70;
    func_078930();
    func_0796E0((int)func_016000);
    func_08E428();
    func_014DF0();
    func_02D828();
    func_0246A8();
    func_016A58();
    func_0009C0();
    func_0022E0();
    func_0118E0();
    func_0266A8();
    func_0119F8();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001693B0;
        func_07B120(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001693D8;
        func_07B120(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00169408;
        func_07B120(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00169430;
        func_07B120(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00169458;
        func_07B120(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00169480;
        func_07B120(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001694A8;
        func_07B120(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001694C8;
        func_07B120(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001694F8;
        func_07B120(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00169510;
        func_07B120(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00169538;
        func_07B120(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00169540;
        func_07B120(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00169560;
        func_07B120(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00169570;
        func_07B120(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00169568;
        func_07B120(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00169568;
        func_07B120(list.entries, 1);
        break;
    }
    }

    func_0800E0();
    func_080E20();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_084C68();
    func_07D858();
    func_1024F8(0x41);
    func_080BE8();
    func_029AF8();
    func_014638();
    func_0147B8(D_00177C78);
    func_0144E0();
    func_016DF8();
    func_07B438();
    int current_kind = D_00177C70;
    D_00182FA8[0x74] = 0;
    *(int *)(D_00182FA8 + 0x8) = current_kind;
    *(int *)(D_00182FA8 + 0x18) = 2;
    func_0244D0();
    func_08F5A0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
