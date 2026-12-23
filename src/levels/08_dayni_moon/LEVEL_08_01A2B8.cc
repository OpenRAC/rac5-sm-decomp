/* RAC5 role
 * Symbol: func_01A2B8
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
 *   ANIM_Init (func_091E70) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_00280628. The
 *   callee func_0183B8 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01A2B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x01A2B8 */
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

extern unsigned char *D_00280628;
extern int D_00264470;
extern const char D_00264478[];
extern unsigned char D_0028062C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_0023CB2C;
extern const LoadList5 D_00255BB0;
extern const LoadList6 D_00255BD8;
extern const LoadList5 D_00255C08;
extern const LoadList5 D_00255C30;
extern const LoadList5 D_00255C58;
extern const LoadList5 D_00255C80;
extern const LoadList4 D_00255CA8;
extern const LoadList6 D_00255CC8;
extern const LoadList3 D_00255CF8;
extern const LoadList5 D_00255D10;
extern const LoadList1 D_00255D68;
extern const LoadList1 D_00255D70;
extern const LoadList4 D_00255D40;
extern const LoadList1 D_00255D60;
extern const LoadList1 D_00255D38;

extern void func_144120(unsigned int address);
extern int func_145DF8(MatrixSetup *setup);
extern int func_144F28(int address);
extern void func_0AB828(int size);
extern void func_02FD10(void);
extern int func_02FD40(int skin, int restore);
extern int func_13B900(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_01A280(int status);
extern int func_08F568(void);
extern int func_090430(int callback_address);
extern void func_0AA6A8(void);
extern void func_0189F0(void);
extern void func_03C9A8(void);
extern void func_02A688(void);
extern void func_01AD10(void);
extern void func_000BB8(void);
extern void func_002590(void);
extern void func_011D68(void);
extern void func_02C890(void);
extern void func_011ED0(void);
extern void func_091E70(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_097230(void);
extern void func_097F70(void);
extern void func_09BDB8(void);
extern void func_094768(void);
extern int func_13CE40(unsigned int key);
extern void func_097D38(void);
extern int func_02FEC8(void);
extern void func_018238(void);
extern void func_0183B8(const char *config);
extern void func_0180E0(void);
extern void func_01B158(void);
extern void func_092188(void);
extern void func_02A4B0(void);
extern void func_0AB888(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_01A2B8(void);
}

int func_01A2B8(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_00264478;

    func_144120((unsigned int)(D_00280628 + 0x14FC0));
    func_145DF8((MatrixSetup *)(D_00280628 + 0x150BC));
    func_144F28((int)(D_00280628 + 0x150BC));
    func_0AB828(0x20000);
    func_02FD10();
    if (!D_0028062C)
        func_02FD40(D_0023CB2C->skin, 0);
    if (!func_13B900(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0028062C)
        func_02FD40(D_0023CB2C->skin, 0);
    level_kind = D_00264470;
    func_08F568();
    func_090430((int)func_01A280);
    func_0AA6A8();
    func_0189F0();
    func_03C9A8();
    func_02A688();
    func_01AD10();
    func_000BB8();
    func_002590();
    func_011D68();
    func_02C890();
    func_011ED0();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_00255BB0;
        func_091E70(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_00255BD8;
        func_091E70(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00255C08;
        func_091E70(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00255C30;
        func_091E70(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00255C58;
        func_091E70(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00255C80;
        func_091E70(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_00255CA8;
        func_091E70(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_00255CC8;
        func_091E70(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_00255CF8;
        func_091E70(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00255D10;
        func_091E70(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00255D38;
        func_091E70(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00255D40;
        func_091E70(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00255D60;
        func_091E70(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00255D70;
        func_091E70(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00255D68;
        func_091E70(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00255D68;
        func_091E70(list.entries, 1);
        break;
    }
    }

    func_097230();
    func_097F70();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_09BDB8();
    func_094768();
    func_13CE40(0x41);
    func_097D38();
    func_02FEC8();
    func_018238();
    func_0183B8(D_00264478);
    func_0180E0();
    func_01B158();
    func_092188();
    int current_kind = D_00264470;
    D_00280628[0x74] = 0;
    *(int *)(D_00280628 + 0x8) = current_kind;
    *(int *)(D_00280628 + 0x18) = 2;
    func_02A4B0();
    func_0AB888();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
