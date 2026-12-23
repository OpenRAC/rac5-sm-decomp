/* RAC5 role
 * Symbol: func_018D38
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
 *   ANIM_Init (func_0866C0) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_00218B28. The
 *   callee func_016ED8 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x018D38; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x018D38 */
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

extern unsigned char *D_00218B28;
extern int D_002043F0;
extern const char D_002043F8[];
extern unsigned char D_00218B2C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001DDDAC;
extern const LoadList5 D_001F5B30;
extern const LoadList6 D_001F5B58;
extern const LoadList5 D_001F5B88;
extern const LoadList5 D_001F5BB0;
extern const LoadList5 D_001F5BD8;
extern const LoadList5 D_001F5C00;
extern const LoadList4 D_001F5C28;
extern const LoadList6 D_001F5C48;
extern const LoadList3 D_001F5C78;
extern const LoadList5 D_001F5C90;
extern const LoadList1 D_001F5CE8;
extern const LoadList1 D_001F5CF0;
extern const LoadList4 D_001F5CC0;
extern const LoadList1 D_001F5CE0;
extern const LoadList1 D_001F5CB8;

extern void func_12BB80(unsigned int address);
extern int func_12D858(MatrixSetup *setup);
extern int func_12C988(int address);
extern void func_09E1E0(int size);
extern void func_02E3F8(void);
extern int func_02E428(int skin, int restore);
extern int func_123360(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_018D00(int status);
extern int func_083ED0(void);
extern int func_084C80(int callback_address);
extern void func_09D060(void);
extern void func_017510(void);
extern void func_0340E0(void);
extern void func_028F78(void);
extern void func_019788(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011D00(void);
extern void func_02AF78(void);
extern void func_011E68(void);
extern void func_0866C0(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_08BA68(void);
extern void func_08C7A8(void);
extern void func_0905F0(void);
extern void func_088FA0(void);
extern int func_1248A0(unsigned int key);
extern void func_08C570(void);
extern int func_02E5B0(void);
extern void func_016D58(void);
extern void func_016ED8(const char *config);
extern void func_016C00(void);
extern void func_019BD0(void);
extern void func_0869D8(void);
extern void func_028DA0(void);
extern void func_09E240(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018D38(void);
}

int func_018D38(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_002043F8;

    func_12BB80((unsigned int)(D_00218B28 + 0x14FC0));
    func_12D858((MatrixSetup *)(D_00218B28 + 0x150BC));
    func_12C988((int)(D_00218B28 + 0x150BC));
    func_09E1E0(0x20000);
    func_02E3F8();
    if (!D_00218B2C)
        func_02E428(D_001DDDAC->skin, 0);
    if (!func_123360(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_00218B2C)
        func_02E428(D_001DDDAC->skin, 0);
    level_kind = D_002043F0;
    func_083ED0();
    func_084C80((int)func_018D00);
    func_09D060();
    func_017510();
    func_0340E0();
    func_028F78();
    func_019788();
    func_000BB8();
    func_002570();
    func_011D00();
    func_02AF78();
    func_011E68();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001F5B30;
        func_0866C0(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001F5B58;
        func_0866C0(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001F5B88;
        func_0866C0(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001F5BB0;
        func_0866C0(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001F5BD8;
        func_0866C0(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001F5C00;
        func_0866C0(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001F5C28;
        func_0866C0(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001F5C48;
        func_0866C0(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001F5C78;
        func_0866C0(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001F5C90;
        func_0866C0(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001F5CB8;
        func_0866C0(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001F5CC0;
        func_0866C0(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001F5CE0;
        func_0866C0(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001F5CF0;
        func_0866C0(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001F5CE8;
        func_0866C0(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001F5CE8;
        func_0866C0(list.entries, 1);
        break;
    }
    }

    func_08BA68();
    func_08C7A8();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_0905F0();
    func_088FA0();
    func_1248A0(0x41);
    func_08C570();
    func_02E5B0();
    func_016D58();
    func_016ED8(D_002043F8);
    func_016C00();
    func_019BD0();
    func_0869D8();
    int current_kind = D_002043F0;
    D_00218B28[0x74] = 0;
    *(int *)(D_00218B28 + 0x8) = current_kind;
    *(int *)(D_00218B28 + 0x18) = 2;
    func_028DA0();
    func_09E240();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
