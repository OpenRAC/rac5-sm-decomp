/* RAC5 role
 * Symbol: func_0196D8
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
 *   ANIM_Init (func_089B60) with pool configurations of 1 to 6 entries,
 *   RENDEREFFECT_Init and Reset, ReleaseBufferCache,
 *   GLOBALWAD_ReleaseTransitionBank. The jump table has the 24 level kinds 1
 *   to 24 and the kind is stored at offset 8 of the block at D_0024C228. The
 *   callee func_017878 starts the systems from the same file name.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0196D8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0196D8 */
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

extern unsigned char *D_0024C228;
extern int D_002336F0;
extern const char D_002336F8[];
extern unsigned char D_0024C22C;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_0020C62C;
extern const LoadList5 D_00224E30;
extern const LoadList6 D_00224E58;
extern const LoadList5 D_00224E88;
extern const LoadList5 D_00224EB0;
extern const LoadList5 D_00224ED8;
extern const LoadList5 D_00224F00;
extern const LoadList4 D_00224F28;
extern const LoadList6 D_00224F48;
extern const LoadList3 D_00224F78;
extern const LoadList5 D_00224F90;
extern const LoadList1 D_00224FE8;
extern const LoadList1 D_00224FF0;
extern const LoadList4 D_00224FC0;
extern const LoadList1 D_00224FE0;
extern const LoadList1 D_00224FB8;

extern void func_130FB0(unsigned int address);
extern int func_132C88(MatrixSetup *setup);
extern int func_131DB8(int address);
extern void func_0A0CB0(int size);
extern void func_02F388(void);
extern int func_02F3B8(int skin, int restore);
extern int func_128630(const char *config);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern int AllocateBufferCache__FUi(unsigned int size);
extern void func_0196A0(int status);
extern int func_087370(void);
extern int func_088120(int callback_address);
extern void func_09FB30(void);
extern void func_017EB0(void);
extern void func_035B18(void);
extern void func_029F08(void);
extern void func_01A120(void);
extern void func_000BB8(void);
extern void func_002598(void);
extern void func_011D20(void);
extern void func_02BF08(void);
extern void func_011E88(void);
extern void func_089B60(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_08EF40(void);
extern void func_08FC80(void);
extern void func_093AC8(void);
extern void func_08C478(void);
extern int func_129B70(unsigned int key);
extern void func_08FA48(void);
extern int func_02F540(void);
extern void func_0176F8(void);
extern void func_017878(const char *config);
extern void func_0175A0(void);
extern void func_01A548(void);
extern void func_089E78(void);
extern void func_029D30(void);
extern void func_0A0D10(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_0196D8(void);
}

int func_0196D8(void)
{
    int level_kind;
    int loaded = 1;
    const char *config = D_002336F8;

    func_130FB0((unsigned int)(D_0024C228 + 0x14FC0));
    func_132C88((MatrixSetup *)(D_0024C228 + 0x150BC));
    func_131DB8((int)(D_0024C228 + 0x150BC));
    func_0A0CB0(0x20000);
    func_02F388();
    if (!D_0024C22C)
        func_02F3B8(D_0020C62C->skin, 0);
    if (!func_128630(config))
        loaded = 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_0024C22C)
        func_02F3B8(D_0020C62C->skin, 0);
    level_kind = D_002336F0;
    func_087370();
    func_088120((int)func_0196A0);
    func_09FB30();
    func_017EB0();
    func_035B18();
    func_029F08();
    func_01A120();
    func_000BB8();
    func_002598();
    func_011D20();
    func_02BF08();
    func_011E88();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_00224E30;
        func_089B60(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_00224E58;
        func_089B60(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_00224E88;
        func_089B60(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_00224EB0;
        func_089B60(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_00224ED8;
        func_089B60(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_00224F00;
        func_089B60(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_00224F28;
        func_089B60(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_00224F48;
        func_089B60(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_00224F78;
        func_089B60(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_00224F90;
        func_089B60(list.entries, 5);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_00224FB8;
        func_089B60(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_00224FC0;
        func_089B60(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_00224FE0;
        func_089B60(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_00224FF0;
        func_089B60(list.entries, 1);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_00224FE8;
        func_089B60(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_00224FE8;
        func_089B60(list.entries, 1);
        break;
    }
    }

    func_08EF40();
    func_08FC80();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_093AC8();
    func_08C478();
    func_129B70(0x41);
    func_08FA48();
    func_02F540();
    func_0176F8();
    func_017878(D_002336F8);
    func_0175A0();
    func_01A548();
    func_089E78();
    int current_kind = D_002336F0;
    D_0024C228[0x74] = 0;
    *(int *)(D_0024C228 + 0x8) = current_kind;
    *(int *)(D_0024C228 + 0x18) = 2;
    func_029D30();
    func_0A0D10();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return loaded;
}
