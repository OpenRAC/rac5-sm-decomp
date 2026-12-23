/* RAC5 role
 * Symbol: func_018010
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
 *   ANIM_Init (func_082FA8) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_001FD2A8. The
 *   callee func_016738 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x018010; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x018010 */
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

extern unsigned char *D_001FD2A8;
extern int D_001EB570;
extern const char D_001EB578[];
extern unsigned char D_001FD2AC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001C4C2C;
extern const LoadList5 D_001DCCB0;
extern const LoadList6 D_001DCCD8;
extern const LoadList5 D_001DCD08;
extern const LoadList5 D_001DCD30;
extern const LoadList5 D_001DCD58;
extern const LoadList5 D_001DCD80;
extern const LoadList4 D_001DCDA8;
extern const LoadList6 D_001DCDC8;
extern const LoadList3 D_001DCDF8;
extern const LoadList5 D_001DCE10;
extern const LoadList1 D_001DCE68;
extern const LoadList1 D_001DCE70;
extern const LoadList4 D_001DCE40;
extern const LoadList1 D_001DCE60;
extern const LoadList1 D_001DCE38;

extern void func_1286E8(unsigned int address);
extern int func_12A3C0(MatrixSetup *setup);
extern int func_1294F0(int address);
extern void func_09A7A8(int size);
extern void func_02CAD8(void);
extern int func_02CB08(int skin, int restore);
extern int func_11FEC8(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_017FD8(int status);
extern int func_0807B8(void);
extern int func_081568(int callback_address);
extern void func_099628(void);
extern void func_016D70(void);
extern void func_0309D0(void);
extern void func_027650(void);
extern void func_018A30(void);
extern void func_0009C0(void);
extern void func_002378(void);
extern void func_011968(void);
extern void func_029658(void);
extern void func_011AD0(void);
extern void func_082FA8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_088110(void);
extern void func_088E50(void);
extern void func_08CC98(void);
extern void func_085888(void);
extern int func_121408(unsigned int key);
extern void func_088C18(void);
extern int func_02CC90(void);
extern void func_0165B8(void);
extern void func_016738(const char *config);
extern void func_016460(void);
extern void func_018DD0(void);
extern void func_0832C0(void);
extern void func_027478(void);
extern void func_09A808(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018010(void);
}

int func_018010(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_001EB578;

    func_1286E8((unsigned int)(D_001FD2A8 + 0x14FC0));
    func_12A3C0((MatrixSetup *)(D_001FD2A8 + 0x150BC));
    func_1294F0((int)(D_001FD2A8 + 0x150BC));
    func_09A7A8(0x20000);
    func_02CAD8();
    if (!D_001FD2AC)
        func_02CB08(D_001C4C2C->skin, 0);
    if (!func_11FEC8(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_001FD2AC)
        func_02CB08(D_001C4C2C->skin, 0);
    level_kind = D_001EB570;
    func_0807B8();
    func_081568((int)func_017FD8);
    func_099628();
    func_016D70();
    func_0309D0();
    func_027650();
    func_018A30();
    func_0009C0();
    func_002378();
    func_011968();
    func_029658();
    func_011AD0();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001DCCB0;
        func_082FA8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001DCCD8;
        func_082FA8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001DCD08;
        func_082FA8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001DCD30;
        func_082FA8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001DCD58;
        func_082FA8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001DCD80;
        func_082FA8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001DCDA8;
        func_082FA8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001DCDC8;
        func_082FA8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001DCDF8;
        func_082FA8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001DCE10;
        func_082FA8(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001DCE38;
        func_082FA8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001DCE40;
        func_082FA8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001DCE60;
        func_082FA8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001DCE70;
        func_082FA8(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001DCE68;
        func_082FA8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001DCE68;
        func_082FA8(list.entries, 1);
        break;
    }
    }

    func_088110();
    func_088E50();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_08CC98();
    func_085888();
    func_121408(0x41);
    func_088C18();
    func_02CC90();
    func_0165B8();
    func_016738(D_001EB578);
    func_016460();
    func_018DD0();
    func_0832C0();
    int current_kind = D_001EB570;
    D_001FD2A8[0x74] = 0;
    *(int *)(D_001FD2A8 + 0x8) = current_kind;
    *(int *)(D_001FD2A8 + 0x18) = 2;
    func_027478();
    func_09A808();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
