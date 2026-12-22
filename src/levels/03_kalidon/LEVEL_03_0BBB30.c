/* RAC5 role
 * Symbol: func_0BBB30
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BDAC0 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BBB30; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BBB30 */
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

extern Scene D_003438B0;
extern unsigned char D_00215085, D_0021510C, D_00207A8D;
extern unsigned char D_0020E8EC, D_0020EA58;
extern int D_0020EA5C;
extern float D_0021508C, D_00215090;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01A9D0(int);
extern void func_0A0820(float, float);
extern void func_0A08F8(float, float);
extern void func_0A0840(void);
extern void func_001000(unsigned int);
extern void func_001438(float);
extern void func_001070(void);
extern void func_0AFDB8(void);
extern int func_131178(int);
extern unsigned char func_001050(int);
extern void func_001250(void);
extern void func_02A4A0(Matrix *, Matrix *);
extern unsigned int func_0011F0(void);
extern void func_098D58(Matrix *, float *, Matrix *, int);
extern void func_01AD78(int);
extern int func_02A1E8(unsigned int);
extern int func_0A0650(int);
extern void func_093AD8(int);
extern void func_0A8D98(void);
extern void func_0A8C00(int, float *);
extern void func_0CA818(void);
extern void func_0C4710(void);
extern void func_0C57C8(void);
extern void func_0D33C0(void);
extern void func_0C1890(void);
extern void func_0C9860(void);
extern void func_0BFAB0(void);
extern void func_0C0358(void);
extern void func_0CFB18(void);
extern void func_0CB470(void);
extern void func_0D44C0(void);
extern void func_0D5450(void);
extern void func_0D5A08(void);
extern void func_0D5D90(void);
extern void func_0BDAC0(void);
extern void func_0BE870(void);
extern void func_0C3558(void);
extern void func_0C36F0(void);
extern void func_0C3E80(void);
extern void func_0C5FB8(void);
extern void func_0C9AE0(void);
extern void func_0C43D8(void);
extern void func_0C9160(void);
extern void func_0C9C38(void);
extern void func_0C3948(void);
extern void func_0CBDF8(void);
extern void func_0CC160(void);
extern void func_0CCAD0(void);
extern void func_0CE100(void);
extern void func_0CE9D8(void);
extern void func_0D1B70(void);
extern void func_0C49B8(void);
extern void func_0D6298(void);
extern void func_0C2C68(void);
extern void func_0C08D8(void);
extern void func_0BB2D8(char *);
extern void func_0AFD30(void);
extern void func_0AFD68(void);
extern void func_0A8DB8(void);
extern void func_0A0EB0(int, unsigned int);

void func_0BBB30(void)
{
    if (!D_00215085) {
        return;
    }
    if (D_0021510C) {
        goto restore_aspect;
    }

    func_01A9D0(1);
    func_0A0820(1.0f, 1.0f);
    func_0A08F8(0.0f, 0.0f);
    func_0A0840();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001438(D_0021508C);
    func_001070();

    if (D_003438B0.mode == 31) {
        func_0AFDB8();
    } else {
        int menu = func_131178(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_00207A8D && func_001050(view)) {
                    func_001000(view);
                    func_001250();
                    func_02A4A0(&first, &second);
                    func_098D58((Matrix *)func_0011F0(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001250();
                    func_01AD78(view);
                }
            }
            func_0AFDB8();
        }
    }

    if (func_02A1E8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A0650)(0);
        D_0020E8EC = 0;
        D_0020EA58 = 0;
        func_093AD8(D_0020EA5C);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001438(D_00215090);
    func_001250();
    func_0A8D98();

    switch (D_003438B0.mode) {
    case 1:
        func_0CA818();
        break;
    case 3:
        func_0C4710();
        break;
    case 2:
        func_0C57C8();
        break;
    case 4:
        func_0D33C0();
        break;
    case 5:
        func_0C1890();
        break;
    case 6:
        func_0A8C00(2, 0);
        func_0C9860();
        break;
    case 7:
        func_0BFAB0();
        break;
    case 8:
        func_0C0358();
        break;
    case 9:
    case 18:
        func_0CFB18();
        break;
    case 10:
        func_0CB470();
        break;
    case 11:
        func_0D44C0();
        break;
    case 21:
        func_0D5450();
        break;
    case 22:
        func_0D5A08();
        break;
    case 24:
        func_0D5D90();
        break;
    case 12:
        func_0BDAC0();
        break;
    case 20:
        func_0BE870();
        break;
    case 13:
        func_0C3558();
        break;
    case 26:
        func_0C36F0();
        break;
    case 27:
        func_0C3E80();
        break;
    case 56:
        func_0C5FB8();
        break;
    case 34:
        func_0C9AE0();
        break;
    case 35:
        func_0C43D8();
        break;
    case 38:
        func_0C9160();
        break;
    case 37:
        func_0C9C38();
        break;
    case 28:
        func_0C3948();
        break;
    case 29:
        func_0CBDF8();
        break;
    case 30:
        func_0CC160();
        break;
    case 31:
        func_0CCAD0();
        break;
    case 32:
        func_0CE100();
        break;
    case 33:
        func_0CE9D8();
        break;
    case 14:
        func_0D1B70();
        break;
    case 15:
        func_0C49B8();
        break;
    case 19:
        func_0D6298();
        break;
    case 16:
        func_0C2C68();
        break;
    case 17:
        func_0C08D8();
        break;
    default:
        func_0BB2D8(0);
        break;
    }

    func_0AFD30();
    if (func_02A1E8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A0650)(1);
        D_0020EA58 = 0;
        func_093AD8(D_0020EA5C);
    }
    func_0AFD68();
    func_0A8DB8();
    func_0A0EB0(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
