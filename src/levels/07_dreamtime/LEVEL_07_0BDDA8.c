/* RAC5 role
 * Symbol: func_0BDDA8
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0BFD38 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0BDDA8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0BDDA8 */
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

extern Scene D_0033E330;
extern unsigned char D_00210D05, D_00210D8C, D_0020370D;
extern unsigned char D_0020A56C, D_0020A6D8;
extern int D_0020A6DC;
extern float D_00210D0C, D_00210D10;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_01B328(int);
extern void func_0A2AA0(float, float);
extern void func_0A2B78(float, float);
extern void func_0A2AC0(void);
extern void func_001000(unsigned int);
extern void func_001410(float);
extern void func_001070(void);
extern void func_0B2038(void);
extern int func_135DB0(int);
extern unsigned char func_001050(int);
extern void func_001228(void);
extern void func_02A9E8(Matrix *, Matrix *);
extern unsigned int func_0011C8(void);
extern void func_09AFB0(Matrix *, float *, Matrix *, int);
extern void func_01B6D0(int);
extern int func_02A730(unsigned int);
extern int func_0A28D0(int);
extern void func_095D30(int);
extern void func_0AB018(void);
extern void func_0AAE80(int, float *);
extern void func_0CCA90(void);
extern void func_0C6988(void);
extern void func_0C7A40(void);
extern void func_0D5638(void);
extern void func_0C3B08(void);
extern void func_0CBAD8(void);
extern void func_0C1D28(void);
extern void func_0C25D0(void);
extern void func_0D1D90(void);
extern void func_0CD6E8(void);
extern void func_0D6738(void);
extern void func_0D76C8(void);
extern void func_0D7C80(void);
extern void func_0D8008(void);
extern void func_0BFD38(void);
extern void func_0C0AE8(void);
extern void func_0C57D0(void);
extern void func_0C5968(void);
extern void func_0C60F8(void);
extern void func_0C8230(void);
extern void func_0CBD58(void);
extern void func_0C6650(void);
extern void func_0CB3D8(void);
extern void func_0CBEB0(void);
extern void func_0C5BC0(void);
extern void func_0CE070(void);
extern void func_0CE3D8(void);
extern void func_0CED48(void);
extern void func_0D0378(void);
extern void func_0D0C50(void);
extern void func_0D3DE8(void);
extern void func_0C6C30(void);
extern void func_0D8510(void);
extern void func_0C4EE0(void);
extern void func_0C2B50(void);
extern void func_0BD550(char *);
extern void func_0B1FB0(void);
extern void func_0B1FE8(void);
extern void func_0AB038(void);
extern void func_0A3130(int, unsigned int);

void func_0BDDA8(void)
{
    if (!D_00210D05) {
        return;
    }
    if (D_00210D8C) {
        goto restore_aspect;
    }

    func_01B328(1);
    func_0A2AA0(1.0f, 1.0f);
    func_0A2B78(0.0f, 0.0f);
    func_0A2AC0();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_001000(0);
    func_001410(D_00210D0C);
    func_001070();

    if (D_0033E330.mode == 31) {
        func_0B2038();
    } else {
        int menu = func_135DB0(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_0020370D && func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_02A9E8(&first, &second);
                    func_09AFB0((Matrix *)func_0011C8(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_001050(view)) {
                    func_001000(view);
                    func_001228();
                    func_01B6D0(view);
                }
            }
            func_0B2038();
        }
    }

    if (func_02A730(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_0A28D0)(0);
        D_0020A56C = 0;
        D_0020A6D8 = 0;
        func_095D30(D_0020A6DC);
    }
    g_AspectRatioMult = 1.0f;
    func_001000(0);
    func_001410(D_00210D10);
    func_001228();
    func_0AB018();

    switch (D_0033E330.mode) {
    case 1:
        func_0CCA90();
        break;
    case 3:
        func_0C6988();
        break;
    case 2:
        func_0C7A40();
        break;
    case 4:
        func_0D5638();
        break;
    case 5:
        func_0C3B08();
        break;
    case 6:
        func_0AAE80(2, 0);
        func_0CBAD8();
        break;
    case 7:
        func_0C1D28();
        break;
    case 8:
        func_0C25D0();
        break;
    case 9:
    case 18:
        func_0D1D90();
        break;
    case 10:
        func_0CD6E8();
        break;
    case 11:
        func_0D6738();
        break;
    case 21:
        func_0D76C8();
        break;
    case 22:
        func_0D7C80();
        break;
    case 24:
        func_0D8008();
        break;
    case 12:
        func_0BFD38();
        break;
    case 20:
        func_0C0AE8();
        break;
    case 13:
        func_0C57D0();
        break;
    case 26:
        func_0C5968();
        break;
    case 27:
        func_0C60F8();
        break;
    case 56:
        func_0C8230();
        break;
    case 34:
        func_0CBD58();
        break;
    case 35:
        func_0C6650();
        break;
    case 38:
        func_0CB3D8();
        break;
    case 37:
        func_0CBEB0();
        break;
    case 28:
        func_0C5BC0();
        break;
    case 29:
        func_0CE070();
        break;
    case 30:
        func_0CE3D8();
        break;
    case 31:
        func_0CED48();
        break;
    case 32:
        func_0D0378();
        break;
    case 33:
        func_0D0C50();
        break;
    case 14:
        func_0D3DE8();
        break;
    case 15:
        func_0C6C30();
        break;
    case 19:
        func_0D8510();
        break;
    case 16:
        func_0C4EE0();
        break;
    case 17:
        func_0C2B50();
        break;
    default:
        func_0BD550(0);
        break;
    }

    func_0B1FB0();
    if (func_02A730(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_0A28D0)(1);
        D_0020A6D8 = 0;
        func_095D30(D_0020A6DC);
    }
    func_0B1FE8();
    func_0AB038();
    func_0A3130(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
