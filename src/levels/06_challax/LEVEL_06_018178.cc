/* RAC5 role
 * Symbol: func_018178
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
 *   ANIM_Init (func_082B80) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_0021E128. The
 *   callee func_016318 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x018178; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x018178 */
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

extern unsigned char *D_0021E128;
extern int D_00209670;
extern const char D_00209678[];
extern unsigned char D_0021E12C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001E2EAC;
extern const LoadList5 D_001FADB0;
extern const LoadList6 D_001FADD8;
extern const LoadList5 D_001FAE08;
extern const LoadList5 D_001FAE30;
extern const LoadList5 D_001FAE58;
extern const LoadList5 D_001FAE80;
extern const LoadList4 D_001FAEA8;
extern const LoadList6 D_001FAEC8;
extern const LoadList3 D_001FAEF8;
extern const LoadList5 D_001FAF10;
extern const LoadList1 D_001FAF68;
extern const LoadList1 D_001FAF70;
extern const LoadList4 D_001FAF40;
extern const LoadList1 D_001FAF60;
extern const LoadList1 D_001FAF38;

extern void func_1292B8(unsigned int address);
extern int func_12AF90(MatrixSetup *setup);
extern int func_12A0C0(int address);
extern void func_09B700(int size);
extern void func_02D978(void);
extern int func_02D9A8(int skin, int restore);
extern int func_120A20(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_018140(int status);
extern int func_080390(void);
extern int func_081140(int callback_address);
extern void func_09A580(void);
extern void func_016950(void);
extern void func_034328(void);
extern void func_0284F8(void);
extern void func_018B98(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011CE8(void);
extern void func_02A4F8(void);
extern void func_011E50(void);
extern void func_082B80(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_087F60(void);
extern void func_088CA0(void);
extern void func_08CAE8(void);
extern void func_085498(void);
extern int func_121F60(unsigned int key);
extern void func_088A68(void);
extern int func_02DB30(void);
extern void func_016198(void);
extern void func_016318(const char *config);
extern void func_016040(void);
extern void func_018FE0(void);
extern void func_082E98(void);
extern void func_028320(void);
extern void func_09B760(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018178(void);
}

int func_018178(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_00209678;

    func_1292B8((unsigned int)(D_0021E128 + 0x14FC0));
    func_12AF90((MatrixSetup *)(D_0021E128 + 0x150BC));
    func_12A0C0((int)(D_0021E128 + 0x150BC));
    func_09B700(0x20000);
    func_02D978();
    if (!D_0021E12C)
        func_02D9A8(D_001E2EAC->skin, 0);
    if (!func_120A20(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0021E12C)
        func_02D9A8(D_001E2EAC->skin, 0);
    level_kind = D_00209670;
    func_080390();
    func_081140((int)func_018140);
    func_09A580();
    func_016950();
    func_034328();
    func_0284F8();
    func_018B98();
    func_000BB8();
    func_002570();
    func_011CE8();
    func_02A4F8();
    func_011E50();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001FADB0;
        func_082B80(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001FADD8;
        func_082B80(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001FAE08;
        func_082B80(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001FAE30;
        func_082B80(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001FAE58;
        func_082B80(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001FAE80;
        func_082B80(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001FAEA8;
        func_082B80(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001FAEC8;
        func_082B80(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001FAEF8;
        func_082B80(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001FAF10;
        func_082B80(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001FAF38;
        func_082B80(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001FAF40;
        func_082B80(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001FAF60;
        func_082B80(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001FAF70;
        func_082B80(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001FAF68;
        func_082B80(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001FAF68;
        func_082B80(list.entries, 1);
        break;
    }
    }

    func_087F60();
    func_088CA0();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_08CAE8();
    func_085498();
    func_121F60(0x41);
    func_088A68();
    func_02DB30();
    func_016198();
    func_016318(D_00209678);
    func_016040();
    func_018FE0();
    func_082E98();
    int current_kind = D_00209670;
    D_0021E128[0x74] = 0;
    *(int *)(D_0021E128 + 0x8) = current_kind;
    *(int *)(D_0021E128 + 0x18) = 2;
    func_028320();
    func_09B760();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
