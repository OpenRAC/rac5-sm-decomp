/* RAC5 role
 * Symbol: func_015C10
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
 *   ANIM_Init (func_06E3E8) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_00179528. The
 *   callee func_014388 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x015C10, LEVEL_21.REL + 0x015C10; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x015C10 */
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

extern unsigned char *D_00179528;
extern int D_0016EF70;
extern const char D_0016EF78[];
extern unsigned char D_0017952C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_00148C2C;
extern const LoadList5 D_001606B0;
extern const LoadList6 D_001606D8;
extern const LoadList5 D_00160708;
extern const LoadList5 D_00160730;
extern const LoadList5 D_00160758;
extern const LoadList5 D_00160780;
extern const LoadList4 D_001607A8;
extern const LoadList6 D_001607C8;
extern const LoadList3 D_001607F8;
extern const LoadList5 D_00160810;
extern const LoadList1 D_00160868;
extern const LoadList1 D_00160870;
extern const LoadList4 D_00160840;
extern const LoadList1 D_00160860;
extern const LoadList1 D_00160838;

extern void func_0F1AB0(unsigned int address);
extern int func_0F3788(MatrixSetup *setup);
extern int func_0F28B8(int address);
extern void func_081828(int size);
extern void func_028B20(void);
extern int func_028B50(int skin, int restore);
extern int func_0EE1F0(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_015BD8(int status);
extern int func_06BBF8(void);
extern int func_06C9A8(int callback_address);
extern void func_0806E8(void);
extern void func_0149C0(void);
extern void func_02D010(void);
extern void func_0238E8(void);
extern void func_016628(void);
extern void func_000710(void);
extern void func_0020C8(void);
extern void func_0116B8(void);
extern void func_025888(void);
extern void func_011820(void);
extern void func_06E3E8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_0732E0(void);
extern void func_073F10(void);
extern void func_077D58(void);
extern void func_070B08(void);
extern int func_0EF730(unsigned int key);
extern void func_073DE8(void);
extern int func_028CD8(void);
extern void func_014208(void);
extern void func_014388(const char *config);
extern void func_0140B0(void);
extern void func_0169C8(void);
extern void func_06E700(void);
extern void func_023710(void);
extern void func_081888(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_015C10(void);
}

int func_015C10(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_0016EF78;

    func_0F1AB0((unsigned int)(D_00179528 + 0x14FC0));
    func_0F3788((MatrixSetup *)(D_00179528 + 0x150BC));
    func_0F28B8((int)(D_00179528 + 0x150BC));
    func_081828(0x20000);
    func_028B20();
    if (!D_0017952C)
        func_028B50(D_00148C2C->skin, 0);
    if (!func_0EE1F0(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0017952C)
        func_028B50(D_00148C2C->skin, 0);
    level_kind = D_0016EF70;
    func_06BBF8();
    func_06C9A8((int)func_015BD8);
    func_0806E8();
    func_0149C0();
    func_02D010();
    func_0238E8();
    func_016628();
    func_000710();
    func_0020C8();
    func_0116B8();
    func_025888();
    func_011820();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001606B0;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001606D8;
        func_06E3E8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00160708;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00160730;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00160758;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00160780;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001607A8;
        func_06E3E8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001607C8;
        func_06E3E8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001607F8;
        func_06E3E8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00160810;
        func_06E3E8(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00160838;
        func_06E3E8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00160840;
        func_06E3E8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00160860;
        func_06E3E8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00160870;
        func_06E3E8(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00160868;
        func_06E3E8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00160868;
        func_06E3E8(list.entries, 1);
        break;
    }
    }

    func_0732E0();
    func_073F10();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_077D58();
    func_070B08();
    func_0EF730(0x41);
    func_073DE8();
    func_028CD8();
    func_014208();
    func_014388(D_0016EF78);
    func_0140B0();
    func_0169C8();
    func_06E700();
    int current_kind = D_0016EF70;
    D_00179528[0x74] = 0;
    *(int *)(D_00179528 + 0x8) = current_kind;
    *(int *)(D_00179528 + 0x18) = 2;
    func_023710();
    func_081888();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
