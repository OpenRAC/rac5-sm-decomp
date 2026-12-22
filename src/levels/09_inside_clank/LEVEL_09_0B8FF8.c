/* RAC5 role
 * Symbol: func_0B8FF8
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BAF88 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B8FF8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B8FF8 */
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

extern Scene D_003101B0;
extern unsigned char D_001E6805, D_001E688C, D_001D920D;
extern unsigned char D_001E006C, D_001E01D8;
extern int D_001E01DC;
extern float D_001E680C, D_001E6810;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01A058(int);
extern void func_09DD50(float, float);
extern void func_09DE28(float, float);
extern void func_09DD70(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0AD2E8(void);
extern int func_12BD48(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_029510(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_095880(Matrix *, float *, Matrix *, int);
extern void func_01A400(int);
extern int func_029258(unsigned int);
extern int func_09DB80(int);
extern void func_090600(int);
extern void func_0A62C8(void);
extern void func_0A6130(int, float *);
extern void func_0C7CE0(void);
extern void func_0C1BD8(void);
extern void func_0C2C90(void);
extern void func_0D0888(void);
extern void func_0BED58(void);
extern void func_0C6D28(void);
extern void func_0BCF78(void);
extern void func_0BD820(void);
extern void func_0CCFE0(void);
extern void func_0C8938(void);
extern void func_0D1988(void);
extern void func_0D2918(void);
extern void func_0D2ED0(void);
extern void func_0D3258(void);
extern void func_0BAF88(void);
extern void func_0BBD38(void);
extern void func_0C0A20(void);
extern void func_0C0BB8(void);
extern void func_0C1348(void);
extern void func_0C3480(void);
extern void func_0C6FA8(void);
extern void func_0C18A0(void);
extern void func_0C6628(void);
extern void func_0C7100(void);
extern void func_0C0E10(void);
extern void func_0C92C0(void);
extern void func_0C9628(void);
extern void func_0C9F98(void);
extern void func_0CB5C8(void);
extern void func_0CBEA0(void);
extern void func_0CF038(void);
extern void func_0C1E80(void);
extern void func_0D3760(void);
extern void func_0C0130(void);
extern void func_0BDDA0(void);
extern void func_0B87A0(char *);
extern void func_0AD260(void);
extern void func_0AD298(void);
extern void func_0A62E8(void);
extern void func_09E3E0(int, unsigned int);

void func_0B8FF8(void)
{
    if (!D_001E6805) {
        return;
    }
    if (D_001E688C) {
        goto restore_aspect;
    }

    func_01A058(1);
    func_09DD50(1.0f, 1.0f);
    func_09DE28(0.0f, 0.0f);
    func_09DD70();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_001E680C);
    func_001070();

    if (D_003101B0.mode == 31) {
        func_0AD2E8();
    } else {
        int menu = func_12BD48(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_001D920D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_029510(&first, &second);
                    func_095880((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01A400(view);
                }
            }
            func_0AD2E8();
        }
    }

    if (func_029258(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_09DB80)(0);
        D_001E006C = 0;
        D_001E01D8 = 0;
        func_090600(D_001E01DC);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_001E6810);
    func_001228();
    func_0A62C8();

    switch (D_003101B0.mode) {
    case 1:
        func_0C7CE0();
        break;
    case 3:
        func_0C1BD8();
        break;
    case 2:
        func_0C2C90();
        break;
    case 4:
        func_0D0888();
        break;
    case 5:
        func_0BED58();
        break;
    case 6:
        func_0A6130(2, 0);
        func_0C6D28();
        break;
    case 7:
        func_0BCF78();
        break;
    case 8:
        func_0BD820();
        break;
    case 9:
    case 18:
        func_0CCFE0();
        break;
    case 10:
        func_0C8938();
        break;
    case 11:
        func_0D1988();
        break;
    case 21:
        func_0D2918();
        break;
    case 22:
        func_0D2ED0();
        break;
    case 24:
        func_0D3258();
        break;
    case 12:
        func_0BAF88();
        break;
    case 20:
        func_0BBD38();
        break;
    case 13:
        func_0C0A20();
        break;
    case 26:
        func_0C0BB8();
        break;
    case 27:
        func_0C1348();
        break;
    case 56:
        func_0C3480();
        break;
    case 34:
        func_0C6FA8();
        break;
    case 35:
        func_0C18A0();
        break;
    case 38:
        func_0C6628();
        break;
    case 37:
        func_0C7100();
        break;
    case 28:
        func_0C0E10();
        break;
    case 29:
        func_0C92C0();
        break;
    case 30:
        func_0C9628();
        break;
    case 31:
        func_0C9F98();
        break;
    case 32:
        func_0CB5C8();
        break;
    case 33:
        func_0CBEA0();
        break;
    case 14:
        func_0CF038();
        break;
    case 15:
        func_0C1E80();
        break;
    case 19:
        func_0D3760();
        break;
    case 16:
        func_0C0130();
        break;
    case 17:
        func_0BDDA0();
        break;
    default:
        func_0B87A0(0);
        break;
    }

    func_0AD260();
    if (func_029258(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_09DB80)(1);
        D_001E01D8 = 0;
        func_090600(D_001E01DC);
    }
    func_0AD298();
    func_0A62E8();
    func_09E3E0(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
