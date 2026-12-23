/* RAC5 role
 * Symbol: func_018530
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
 *   ANIM_Init (func_07FBC8) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_001FE828. The
 *   callee func_016900 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x018530; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x018530 */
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

extern unsigned char *D_001FE828;
extern int D_001ED970;
extern const char D_001ED978[];
extern unsigned char D_001FE82C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001C73AC;
extern const LoadList5 D_001DF0B0;
extern const LoadList6 D_001DF0D8;
extern const LoadList5 D_001DF108;
extern const LoadList5 D_001DF130;
extern const LoadList5 D_001DF158;
extern const LoadList5 D_001DF180;
extern const LoadList4 D_001DF1A8;
extern const LoadList6 D_001DF1C8;
extern const LoadList3 D_001DF1F8;
extern const LoadList5 D_001DF210;
extern const LoadList1 D_001DF268;
extern const LoadList1 D_001DF270;
extern const LoadList4 D_001DF240;
extern const LoadList1 D_001DF260;
extern const LoadList1 D_001DF238;

extern void func_124360(unsigned int address);
extern int func_126038(MatrixSetup *setup);
extern int func_125168(int address);
extern void func_097C70(int size);
extern void func_02CF20(void);
extern int func_02CF50(int skin, int restore);
extern int func_11B240(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_0184F8(int status);
extern int func_07D3D8(void);
extern int func_07E188(int callback_address);
extern void func_096AF0(void);
extern void func_016F38(void);
extern void func_030E08(void);
extern void func_027C80(void);
extern void func_018F50(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011CF8(void);
extern void func_029C88(void);
extern void func_011E60(void);
extern void func_07FBC8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_084D30(void);
extern void func_085A70(void);
extern void func_0898B8(void);
extern void func_0824A8(void);
extern int func_11C780(unsigned int key);
extern void func_085838(void);
extern int func_02D0D8(void);
extern void func_016780(void);
extern void func_016900(const char *config);
extern void func_016628(void);
extern void func_0192F0(void);
extern void func_07FEE0(void);
extern void func_027AA8(void);
extern void func_097CD0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_018530(void);
}

int func_018530(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_001ED978;

    func_124360((unsigned int)(D_001FE828 + 0x14FC0));
    func_126038((MatrixSetup *)(D_001FE828 + 0x150BC));
    func_125168((int)(D_001FE828 + 0x150BC));
    func_097C70(0x20000);
    func_02CF20();
    if (!D_001FE82C)
        func_02CF50(D_001C73AC->skin, 0);
    if (!func_11B240(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_001FE82C)
        func_02CF50(D_001C73AC->skin, 0);
    level_kind = D_001ED970;
    func_07D3D8();
    func_07E188((int)func_0184F8);
    func_096AF0();
    func_016F38();
    func_030E08();
    func_027C80();
    func_018F50();
    func_000BB8();
    func_002570();
    func_011CF8();
    func_029C88();
    func_011E60();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001DF0B0;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001DF0D8;
        func_07FBC8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001DF108;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001DF130;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001DF158;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001DF180;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001DF1A8;
        func_07FBC8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001DF1C8;
        func_07FBC8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001DF1F8;
        func_07FBC8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001DF210;
        func_07FBC8(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001DF238;
        func_07FBC8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001DF240;
        func_07FBC8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001DF260;
        func_07FBC8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001DF270;
        func_07FBC8(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001DF268;
        func_07FBC8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001DF268;
        func_07FBC8(list.entries, 1);
        break;
    }
    }

    func_084D30();
    func_085A70();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_0898B8();
    func_0824A8();
    func_11C780(0x41);
    func_085838();
    func_02D0D8();
    func_016780();
    func_016900(D_001ED978);
    func_016628();
    func_0192F0();
    func_07FEE0();
    int current_kind = D_001ED970;
    D_001FE828[0x74] = 0;
    *(int *)(D_001FE828 + 0x8) = current_kind;
    *(int *)(D_001FE828 + 0x18) = 2;
    func_027AA8();
    func_097CD0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
