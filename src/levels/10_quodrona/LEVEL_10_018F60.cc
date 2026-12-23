/* RAC5 role
 * Symbol: func_018F60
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
 *   ANIM_Init (func_08A0D8) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_0023A7A8. The
 *   callee func_017130 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x018F60; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x018F60 */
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

extern unsigned char *D_0023A7A8;
extern int D_00223780;
extern const char D_00223788[];
extern unsigned char D_0023A7AC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001FCFAC;
extern const LoadList5 D_00214EB0;
extern const LoadList6 D_00214ED8;
extern const LoadList5 D_00214F08;
extern const LoadList5 D_00214F30;
extern const LoadList5 D_00214F58;
extern const LoadList5 D_00214F80;
extern const LoadList4 D_00214FA8;
extern const LoadList6 D_00214FC8;
extern const LoadList3 D_00214FF8;
extern const LoadList5 D_00215010;
extern const LoadList1 D_00215068;
extern const LoadList1 D_00215070;
extern const LoadList4 D_00215040;
extern const LoadList1 D_00215060;
extern const LoadList1 D_00215038;

extern void func_130A48(unsigned int address);
extern int func_132740(MatrixSetup *setup);
extern int func_131870(int address);
extern void func_0A2048(int size);
extern void func_02F420(void);
extern int func_02F450(int skin, int restore);
extern int func_128228(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_018F28(int status);
extern int func_087880(void);
extern int func_088630(int callback_address);
extern void func_0A0E88(void);
extern void func_017768(void);
extern void func_036288(void);
extern void func_029EE8(void);
extern void func_019A38(void);
extern void func_000948(void);
extern void func_002320(void);
extern void func_011AA8(void);
extern void func_02BFA0(void);
extern void func_011C10(void);
extern void func_08A0D8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_08F680(void);
extern void func_0903C0(void);
extern void func_094208(void);
extern void func_08CBB8(void);
extern int func_129768(unsigned int key);
extern void func_090188(void);
extern int func_02F5D8(void);
extern void func_016FB0(void);
extern void func_017130(const char *config);
extern void func_016E58(void);
extern void func_019E60(void);
extern void func_08A3F0(void);
extern void func_029D10(void);
extern void func_0A20A8(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018F60(void);
}

int func_018F60(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_00223788;

    func_130A48((unsigned int)(D_0023A7A8 + 0x14FC0));
    func_132740((MatrixSetup *)(D_0023A7A8 + 0x150BC));
    func_131870((int)(D_0023A7A8 + 0x150BC));
    func_0A2048(0x20000);
    func_02F420();
    if (!D_0023A7AC)
        func_02F450(D_001FCFAC->skin, 0);
    if (!func_128228(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0023A7AC)
        func_02F450(D_001FCFAC->skin, 0);
    level_kind = D_00223780;
    func_087880();
    func_088630((int)func_018F28);
    func_0A0E88();
    func_017768();
    func_036288();
    func_029EE8();
    func_019A38();
    func_000948();
    func_002320();
    func_011AA8();
    func_02BFA0();
    func_011C10();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_00214EB0;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_00214ED8;
        func_08A0D8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00214F08;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00214F30;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00214F58;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00214F80;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_00214FA8;
        func_08A0D8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_00214FC8;
        func_08A0D8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_00214FF8;
        func_08A0D8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00215010;
        func_08A0D8(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00215038;
        func_08A0D8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00215040;
        func_08A0D8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00215060;
        func_08A0D8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00215070;
        func_08A0D8(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00215068;
        func_08A0D8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00215068;
        func_08A0D8(list.entries, 1);
        break;
    }
    }

    func_08F680();
    func_0903C0();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_094208();
    func_08CBB8();
    func_129768(0x41);
    func_090188();
    func_02F5D8();
    func_016FB0();
    func_017130(D_00223788);
    func_016E58();
    func_019E60();
    func_08A3F0();
    int current_kind = D_00223780;
    D_0023A7A8[0x74] = 0;
    *(int *)(D_0023A7A8 + 0x8) = current_kind;
    *(int *)(D_0023A7A8 + 0x18) = 2;
    func_029D10();
    func_0A20A8();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
