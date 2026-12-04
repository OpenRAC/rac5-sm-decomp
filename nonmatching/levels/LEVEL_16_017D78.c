typedef struct {
    unsigned int entry_size;
    unsigned int entry_count;
} LoadRecord;

typedef struct { LoadRecord entries[1]; } LoadList1;
typedef struct { LoadRecord entries[3]; } LoadList3;
typedef struct { LoadRecord entries[4]; } LoadList4;
typedef struct { LoadRecord entries[5]; } LoadList5;
typedef struct { LoadRecord entries[6]; } LoadList6;

typedef struct {
    unsigned char pad_00[8];
    int level_kind;
    unsigned char pad_0C[0xC];
    int mode;
    unsigned char pad_1C[0x58];
    unsigned char status;
} LevelInfo;

typedef struct MatrixSetup MatrixSetup;

extern LevelInfo *D_001E00A8;
extern int D_001D04A0;
extern const char D_001D04A8[];
extern const LoadList5 D_001C0F20;
extern const LoadList6 D_001C0F48;
extern const LoadList5 D_001C0F78;
extern const LoadList5 D_001C0FA0;
extern const LoadList5 D_001C0FC8;
extern const LoadList5 D_001C0FF0;
extern const LoadList4 D_001C1018;
extern const LoadList6 D_001C1038;
extern const LoadList3 D_001C1068;
extern const LoadList5 D_001C1080;
extern const LoadList1 D_001C10D8;
extern const LoadList1 D_001C10E0;
extern const LoadList4 D_001C10B0;
extern const LoadList1 D_001C10D0;
extern const LoadList1 D_001C10A8;

extern void func_10FA68(unsigned int address);
extern int func_111630(MatrixSetup *setup);
extern int func_110760(int address);
extern void func_090190(void);
extern void func_02CDA8(void);
extern int func_02D048(void);
extern int func_1071F8(void);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_017D28(int status);
extern int func_078A58(void);
extern int func_0798A0(int callback_address);
extern void func_08F060(void);
extern void func_016680(void);
extern void func_033AA8(void);
extern void func_027B68(void);
extern void func_018778(void);
extern void func_000680(void);
extern void func_002168(void);
extern void func_011750(void);
extern void func_029B10(void);
extern void func_0118B8(void);
extern void func_07B2E8(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_080520(void);
extern void func_0812A8(void);
extern void func_0850F0(void);
extern void func_07DA58(void);
extern int func_108748(unsigned int key);
extern void func_081070(void);
extern int func_02D378(void);
extern void func_015EB8(void);
extern void func_016038(const char *config);
extern void func_015D78(void);
extern void func_018B50(void);
extern int func_07B600(void);
extern void func_027990(void);
extern void func_0901F0(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_017D78(void)
{
    int config_loaded;
    int level_kind;

    func_10FA68((unsigned int)((unsigned char *)D_001E00A8 + 0x14FC0));
    func_111630((MatrixSetup *)((unsigned char *)D_001E00A8 + 0x150BC));
    func_110760((int)((unsigned char *)D_001E00A8 + 0x150BC));
    func_090190();
    func_02CDA8();
    func_02D048();
    level_kind = D_001D04A0;
    config_loaded = func_1071F8() != 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);

    func_078A58();
    func_0798A0((int)func_017D28);
    func_08F060();
    func_016680();
    func_033AA8();
    func_027B68();
    func_018778();
    func_000680();
    func_002168();
    func_011750();
    func_029B10();
    func_0118B8();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_001C0F20;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_001C0F48;
        func_07B2E8(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_001C0F78;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_001C0FA0;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_001C0FC8;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_001C0FF0;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_001C1018;
        func_07B2E8(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_001C1038;
        func_07B2E8(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_001C1068;
        func_07B2E8(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_001C1080;
        func_07B2E8(list.entries, 5);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_001C10D8;
        func_07B2E8(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_001C10E0;
        func_07B2E8(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_001C10B0;
        func_07B2E8(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_001C10D0;
        func_07B2E8(list.entries, 1);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_001C10A8;
        func_07B2E8(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_001C10D8;
        func_07B2E8(list.entries, 1);
        break;
    }
    }

    func_080520();
    func_0812A8();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_0850F0();
    func_07DA58();
    func_108748(0x41);
    func_081070();
    func_02D378();
    func_015EB8();
    func_016038(D_001D04A8);
    func_015D78();
    func_018B50();
    func_07B600();
    level_kind = D_001D04A0;
    D_001E00A8->status = 0;
    D_001E00A8->level_kind = level_kind;
    D_001E00A8->mode = 2;
    func_027990();
    func_0901F0();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return config_loaded;
}

/*
 * USA LEVEL_16.REL 0x017D78 to 0x0184EC exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1860 of 1908 code bytes, 424 differing words, first at +0x0.
 * Packed switch table has 19 differing words, first at +0x0.
 * Review the effective 1071F8 contract, then compare aggregate copies and separate retail default and case call sites.
 */
