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

extern LevelInfo *D_002313A8;
extern int D_0021A7F0;
extern const char D_0021A7F8[];
extern unsigned char D_002313AC;
typedef struct {
    unsigned char pad_00[0x1C7E];
    signed char skin;
} SaveInfo;
extern SaveInfo *D_001F3FAC;
extern const LoadList5 D_0020BF30;
extern const LoadList6 D_0020BF58;
extern const LoadList5 D_0020BF88;
extern const LoadList5 D_0020BFB0;
extern const LoadList5 D_0020BFD8;
extern const LoadList5 D_0020C000;
extern const LoadList4 D_0020C028;
extern const LoadList6 D_0020C048;
extern const LoadList3 D_0020C078;
extern const LoadList5 D_0020C090;
extern const LoadList1 D_0020C0E8;
extern const LoadList1 D_0020C0F0;
extern const LoadList4 D_0020C0C0;
extern const LoadList1 D_0020C0E0;
extern const LoadList1 D_0020C0B8;

extern void func_132BE8(unsigned int address);
extern int func_1348C0(MatrixSetup *setup);
extern int func_1339F0(int address);
extern void func_0A0F30(void);
extern void func_02F598(void);
extern void func_02F5C8(int skin, int restore);
extern int func_12A3C8(void);
extern void GlobalWad_ResetLoadedFlags__Fv(void);
extern void AllocateBufferCache__FUi(unsigned int size);
extern void func_019890(int status);
extern int func_087518(void);
extern int func_0882C8(int callback_address);
extern void func_09FDA8(void);
extern void func_018100(void);
extern void func_0378D8(void);
extern void func_02A110(void);
extern void func_01A398(void);
extern void func_000BB8(void);
extern void func_002570(void);
extern void func_011D00(void);
extern void func_02C118(void);
extern void func_011E68(void);
extern void func_089D40(const LoadRecord *records, int count);
extern void RENDEREFFECT_Init__Fv(void);
extern void RENDEREFFECT_Reset__Fv(void);
extern void func_08F310(void);
extern void func_090050(void);
extern void func_093E98(void);
extern void func_08C848(void);
extern int func_12B908(unsigned int key);
extern void func_08FE18(void);
extern int func_02F750(void);
extern void func_017948(void);
extern void func_017AC8(const char *config);
extern void func_0177F0(void);
extern void func_01A7E0(void);
extern int func_08A058(void);
extern void func_029F38(void);
extern void func_0A0F90(void);
extern void ReleaseBufferCache__Fv(void);
extern void GLOBALWAD_ReleaseTransitionBank__Fv(void);

int func_0198C8(void)
{
    int config_loaded;
    int level_kind;

    func_132BE8((unsigned int)((unsigned char *)D_002313A8 + 0x14FC0));
    func_1348C0((MatrixSetup *)((unsigned char *)D_002313A8 + 0x150BC));
    func_1339F0((int)((unsigned char *)D_002313A8 + 0x150BC));
    func_0A0F30();
    func_02F598();
    if (!D_002313AC)
        func_02F5C8(D_001F3FAC->skin, 0);
    config_loaded = func_12A3C8() != 0;
    GlobalWad_ResetLoadedFlags__Fv();
    AllocateBufferCache__FUi(0x200000);
    if (D_002313AC)
        func_02F5C8(D_001F3FAC->skin, 0);
    level_kind = D_0021A7F0;
    func_087518();
    func_0882C8((int)func_019890);
    func_09FDA8();
    func_018100();
    func_0378D8();
    func_02A110();
    func_01A398();
    func_000BB8();
    func_002570();
    func_011D00();
    func_02C118();
    func_011E68();

    switch (level_kind) {
    case 1: {
        LoadList5 list = D_0020BF30;
        func_089D40(list.entries, 5);
        break;
    }
    case 2: {
        LoadList6 list = D_0020BF58;
        func_089D40(list.entries, 6);
        break;
    }
    case 3: {
        LoadList5 list = D_0020BF88;
        func_089D40(list.entries, 5);
        break;
    }
    case 4: {
        LoadList5 list = D_0020BFB0;
        func_089D40(list.entries, 5);
        break;
    }
    case 5: {
        LoadList5 list = D_0020BFD8;
        func_089D40(list.entries, 5);
        break;
    }
    case 6: {
        LoadList5 list = D_0020C000;
        func_089D40(list.entries, 5);
        break;
    }
    case 7: {
        LoadList4 list = D_0020C028;
        func_089D40(list.entries, 4);
        break;
    }
    case 8: {
        LoadList6 list = D_0020C048;
        func_089D40(list.entries, 6);
        break;
    }
    case 9: {
        LoadList3 list = D_0020C078;
        func_089D40(list.entries, 3);
        break;
    }
    case 10: {
        LoadList5 list = D_0020C090;
        func_089D40(list.entries, 5);
        break;
    }
    case 12:
    case 24: {
        LoadList1 list = D_0020C0E8;
        func_089D40(list.entries, 1);
        break;
    }
    case 15:
    case 21: {
        LoadList1 list = D_0020C0F0;
        func_089D40(list.entries, 1);
        break;
    }
    case 16:
    case 17:
    case 18:
    case 19: {
        LoadList4 list = D_0020C0C0;
        func_089D40(list.entries, 4);
        break;
    }
    case 20: {
        LoadList1 list = D_0020C0E0;
        func_089D40(list.entries, 1);
        break;
    }
    case 22:
    case 23: {
        LoadList1 list = D_0020C0B8;
        func_089D40(list.entries, 1);
        break;
    }
    default: {
        LoadList1 list = D_0020C0E8;
        func_089D40(list.entries, 1);
        break;
    }
    }

    func_08F310();
    func_090050();
    RENDEREFFECT_Init__Fv();
    RENDEREFFECT_Reset__Fv();
    func_093E98();
    func_08C848();
    func_12B908(0x41);
    func_08FE18();
    func_02F750();
    func_017948();
    func_017AC8(D_0021A7F8);
    func_0177F0();
    func_01A7E0();
    func_08A058();
    level_kind = D_0021A7F0;
    D_002313A8->status = 0;
    D_002313A8->level_kind = level_kind;
    D_002313A8->mode = 2;
    func_029F38();
    func_0A0F90();
    ReleaseBufferCache__Fv();
    GLOBALWAD_ReleaseTransitionBank__Fv();
    return config_loaded;
}

/*
 * USA LEVEL_01.REL 0x0198C8 to 0x01A060 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1904 of 1944 code bytes, 476 differing words, first at +0x0.
 * Packed switch table has 24 differing words, first at +0x0.
 * Compare aggregate load records and their placement-specific bindings. Review why the retail caller still prepares an unused 12A3C8 operand.
 */
