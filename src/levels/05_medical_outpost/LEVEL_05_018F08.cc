/* RAC5 role
 * Symbol: func_018F08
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
 *   ANIM_Init (func_087660) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_0021D0A8. The
 *   callee func_017160 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x018F08; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x018F08 */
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

extern unsigned char *D_0021D0A8;
extern int D_002096F0;
extern const char D_002096F8[];
extern unsigned char D_0021D0AC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001E332C;
extern const LoadList5 D_001FAE30;
extern const LoadList6 D_001FAE58;
extern const LoadList5 D_001FAE88;
extern const LoadList5 D_001FAEB0;
extern const LoadList5 D_001FAED8;
extern const LoadList5 D_001FAF00;
extern const LoadList4 D_001FAF28;
extern const LoadList6 D_001FAF48;
extern const LoadList3 D_001FAF78;
extern const LoadList5 D_001FAF90;
extern const LoadList1 D_001FAFE8;
extern const LoadList1 D_001FAFF0;
extern const LoadList4 D_001FAFC0;
extern const LoadList1 D_001FAFE0;
extern const LoadList1 D_001FAFB8;

extern void func_12E560(unsigned int address);
extern int func_130238(MatrixSetup *setup);
extern int func_12F368(int address);
extern void func_09F4F0(int size);
extern void func_02E250(void);
extern int func_02E280(int skin, int restore);
extern int func_125D40(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_018ED0(int status);
extern int func_084E70(void);
extern int func_085C20(int callback_address);
extern void func_09E360(void);
extern void func_017798(void);
extern void func_0355E8(void);
extern void func_028D88(void);
extern void func_019930(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011D00(void);
extern void func_02ADD0(void);
extern void func_011E68(void);
extern void func_087660(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_08CA08(void);
extern void func_08D748(void);
extern void func_091590(void);
extern void func_089F40(void);
extern int func_127280(unsigned int key);
extern void func_08D510(void);
extern int func_02E408(void);
extern void func_016FE0(void);
extern void func_017160(const char *config);
extern void func_016E88(void);
extern void func_019D78(void);
extern void func_087978(void);
extern void func_028BB0(void);
extern void func_09F550(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018F08(void);
}

int func_018F08(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_002096F8;

    func_12E560((unsigned int)(D_0021D0A8 + 0x14FC0));
    func_130238((MatrixSetup *)(D_0021D0A8 + 0x150BC));
    func_12F368((int)(D_0021D0A8 + 0x150BC));
    func_09F4F0(0x20000);
    func_02E250();
    if (!D_0021D0AC)
        func_02E280(D_001E332C->skin, 0);
    if (!func_125D40(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0021D0AC)
        func_02E280(D_001E332C->skin, 0);
    level_kind = D_002096F0;
    func_084E70();
    func_085C20((int)func_018ED0);
    func_09E360();
    func_017798();
    func_0355E8();
    func_028D88();
    func_019930();
    func_000BB8();
    func_002570();
    func_011D00();
    func_02ADD0();
    func_011E68();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001FAE30;
        func_087660(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001FAE58;
        func_087660(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001FAE88;
        func_087660(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001FAEB0;
        func_087660(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001FAED8;
        func_087660(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001FAF00;
        func_087660(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001FAF28;
        func_087660(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001FAF48;
        func_087660(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001FAF78;
        func_087660(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001FAF90;
        func_087660(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001FAFB8;
        func_087660(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001FAFC0;
        func_087660(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001FAFE0;
        func_087660(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001FAFF0;
        func_087660(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001FAFE8;
        func_087660(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001FAFE8;
        func_087660(list.entries, 1);
        break;
    }
    }

    func_08CA08();
    func_08D748();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_091590();
    func_089F40();
    func_127280(0x41);
    func_08D510();
    func_02E408();
    func_016FE0();
    func_017160(D_002096F8);
    func_016E88();
    func_019D78();
    func_087978();
    int current_kind = D_002096F0;
    D_0021D0A8[0x74] = 0;
    *(int *)(D_0021D0A8 + 0x8) = current_kind;
    *(int *)(D_0021D0A8 + 0x18) = 2;
    func_028BB0();
    func_09F550();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
