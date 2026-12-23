/* RAC5 role
 * Symbol: func_01A2C8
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
 *   ANIM_Init (func_090638) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_002488A8. The
 *   callee func_018458 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x01A2C8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x01A2C8 */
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

extern unsigned char *D_002488A8;
extern int D_0022F770;
extern const char D_0022F778[];
extern unsigned char D_002488AC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_00208C2C;
extern const LoadList5 D_00220EB0;
extern const LoadList6 D_00220ED8;
extern const LoadList5 D_00220F08;
extern const LoadList5 D_00220F30;
extern const LoadList5 D_00220F58;
extern const LoadList5 D_00220F80;
extern const LoadList4 D_00220FA8;
extern const LoadList6 D_00220FC8;
extern const LoadList3 D_00220FF8;
extern const LoadList5 D_00221010;
extern const LoadList1 D_00221068;
extern const LoadList1 D_00221070;
extern const LoadList4 D_00221040;
extern const LoadList1 D_00221060;
extern const LoadList1 D_00221038;

extern void func_138F98(unsigned int address);
extern int func_13AC70(MatrixSetup *setup);
extern int func_139DA0(int address);
extern void func_0A7840(int size);
extern void func_02FD58(void);
extern int func_02FD88(int skin, int restore);
extern int func_130778(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_01A290(int status);
extern int func_08DE48(void);
extern int func_08EBF8(int callback_address);
extern void func_0A6698(void);
extern void func_018A90(void);
extern void func_03C320(void);
extern void func_02A8D8(void);
extern void func_01ACF8(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011CE8(void);
extern void func_02C8D8(void);
extern void func_011E50(void);
extern void func_090638(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_0959E0(void);
extern void func_096720(void);
extern void func_09A568(void);
extern void func_092F18(void);
extern int func_131CB8(unsigned int key);
extern void func_0964E8(void);
extern int func_02FF10(void);
extern void func_0182D8(void);
extern void func_018458(const char *config);
extern void func_018180(void);
extern void func_01B140(void);
extern void func_090950(void);
extern void func_02A700(void);
extern void func_0A78A0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_01A2C8(void);
}

int func_01A2C8(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_0022F778;

    func_138F98((unsigned int)(D_002488A8 + 0x14FC0));
    func_13AC70((MatrixSetup *)(D_002488A8 + 0x150BC));
    func_139DA0((int)(D_002488A8 + 0x150BC));
    func_0A7840(0x20000);
    func_02FD58();
    if (!D_002488AC)
        func_02FD88(D_00208C2C->skin, 0);
    if (!func_130778(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_002488AC)
        func_02FD88(D_00208C2C->skin, 0);
    level_kind = D_0022F770;
    func_08DE48();
    func_08EBF8((int)func_01A290);
    func_0A6698();
    func_018A90();
    func_03C320();
    func_02A8D8();
    func_01ACF8();
    func_000BB8();
    func_002570();
    func_011CE8();
    func_02C8D8();
    func_011E50();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_00220EB0;
        func_090638(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_00220ED8;
        func_090638(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00220F08;
        func_090638(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00220F30;
        func_090638(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00220F58;
        func_090638(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00220F80;
        func_090638(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_00220FA8;
        func_090638(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_00220FC8;
        func_090638(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_00220FF8;
        func_090638(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00221010;
        func_090638(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00221038;
        func_090638(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00221040;
        func_090638(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00221060;
        func_090638(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00221070;
        func_090638(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00221068;
        func_090638(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00221068;
        func_090638(list.entries, 1);
        break;
    }
    }

    func_0959E0();
    func_096720();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_09A568();
    func_092F18();
    func_131CB8(0x41);
    func_0964E8();
    func_02FF10();
    func_0182D8();
    func_018458(D_0022F778);
    func_018180();
    func_01B140();
    func_090950();
    int current_kind = D_0022F770;
    D_002488A8[0x74] = 0;
    *(int *)(D_002488A8 + 0x8) = current_kind;
    *(int *)(D_002488A8 + 0x18) = 2;
    func_02A700();
    func_0A78A0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
