/* RAC5 role
 * Symbol: func_0BBD48
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BDCD8 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BBD48; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0BBD48 */
typedef struct {
    unsigned char pad00[0x10];
    int mode;
} Scene;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    unsigned char pad00[0x54];
    void *list;
} DisplayLists;

extern Scene D_00328A30;
extern unsigned char D_001FCA05, D_001FCA8C, D_001EF40D;
extern unsigned char D_001F626C, D_001F63D8;
extern int D_001F63DC;
extern float D_001FCA0C, D_001FCA10;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01AC68(int);
extern void func_0A0AA0(float, float);
extern void func_0A0B78(float, float);
extern void func_0A0AC0(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0B0038(void);
extern int func_132DB0(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_02A6A8(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_098FD0(Matrix *, float *, Matrix *, int);
extern void func_01B010(int);
extern int func_02A3F0(unsigned int);
extern int func_0A08C8(int);
extern void func_093EA8(int);
extern void func_0A9018(void);
extern void func_0A8E80(int, float *);
extern void func_0CAA30(void);
extern void func_0C4928(void);
extern void func_0C59E0(void);
extern void func_0D35D8(void);
extern void func_0C1AA8(void);
extern void func_0C9A78(void);
extern void func_0BFCC8(void);
extern void func_0C0570(void);
extern void func_0CFD30(void);
extern void func_0CB688(void);
extern void func_0D46D8(void);
extern void func_0D5668(void);
extern void func_0D5C20(void);
extern void func_0D5FA8(void);
extern void func_0BDCD8(void);
extern void func_0BEA88(void);
extern void func_0C3770(void);
extern void func_0C3908(void);
extern void func_0C4098(void);
extern void func_0C61D0(void);
extern void func_0C9CF8(void);
extern void func_0C45F0(void);
extern void func_0C9378(void);
extern void func_0C9E50(void);
extern void func_0C3B60(void);
extern void func_0CC010(void);
extern void func_0CC378(void);
extern void func_0CCCE8(void);
extern void func_0CE318(void);
extern void func_0CEBF0(void);
extern void func_0D1D88(void);
extern void func_0C4BD0(void);
extern void func_0D64B0(void);
extern void func_0C2E80(void);
extern void func_0C0AF0(void);
extern void func_0BB4F0(char *);
extern void func_0AFFB0(void);
extern void func_0AFFE8(void);
extern void func_0A9038(void);
extern void func_0A1130(int, unsigned int);

void func_0BBD48(void)
{
    if (!D_001FCA05) {
        return;
    }
    if (D_001FCA8C) {
        goto restore_aspect;
    }

    func_01AC68(1);
    func_0A0AA0(1.0f, 1.0f);
    func_0A0B78(0.0f, 0.0f);
    func_0A0AC0();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_001FCA0C);
    func_001070();

    if (D_00328A30.mode == 31) {
        func_0B0038();
    } else {
        int menu = func_132DB0(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001EF40D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_02A6A8(&first, &second);
                    func_098FD0((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01B010(view);
                }
            }
            func_0B0038();
        }
    }

    if (func_02A3F0(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A08C8)(0);
        D_001F626C = 0;
        D_001F63D8 = 0;
        func_093EA8(D_001F63DC);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_001FCA10);
    func_001228();
    func_0A9018();

    switch (D_00328A30.mode) {
    case 1:
        func_0CAA30();
        break;
    case 3:
        func_0C4928();
        break;
    case 2:
        func_0C59E0();
        break;
    case 4:
        func_0D35D8();
        break;
    case 5:
        func_0C1AA8();
        break;
    case 6:
        func_0A8E80(2, 0);
        func_0C9A78();
        break;
    case 7:
        func_0BFCC8();
        break;
    case 8:
        func_0C0570();
        break;
    case 9:
    case 18:
        func_0CFD30();
        break;
    case 10:
        func_0CB688();
        break;
    case 11:
        func_0D46D8();
        break;
    case 21:
        func_0D5668();
        break;
    case 22:
        func_0D5C20();
        break;
    case 24:
        func_0D5FA8();
        break;
    case 12:
        func_0BDCD8();
        break;
    case 20:
        func_0BEA88();
        break;
    case 13:
        func_0C3770();
        break;
    case 26:
        func_0C3908();
        break;
    case 27:
        func_0C4098();
        break;
    case 56:
        func_0C61D0();
        break;
    case 34:
        func_0C9CF8();
        break;
    case 35:
        func_0C45F0();
        break;
    case 38:
        func_0C9378();
        break;
    case 37:
        func_0C9E50();
        break;
    case 28:
        func_0C3B60();
        break;
    case 29:
        func_0CC010();
        break;
    case 30:
        func_0CC378();
        break;
    case 31:
        func_0CCCE8();
        break;
    case 32:
        func_0CE318();
        break;
    case 33:
        func_0CEBF0();
        break;
    case 14:
        func_0D1D88();
        break;
    case 15:
        func_0C4BD0();
        break;
    case 19:
        func_0D64B0();
        break;
    case 16:
        func_0C2E80();
        break;
    case 17:
        func_0C0AF0();
        break;
    default:
        func_0BB4F0(0);
        break;
    }

    func_0AFFB0();
    if (func_02A3F0(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A08C8)(1);
        D_001F63D8 = 0;
        func_093EA8(D_001F63DC);
    }
    func_0AFFE8();
    func_0A9038();
    func_0A1130(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
