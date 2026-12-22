/* RAC5 role
 * Symbol: func_09C390
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_09E320 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09C390, LEVEL_21.REL + 0x09C390; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x09C390 */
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

extern Scene D_00240270;
extern unsigned char D_00151685, D_0015170C, D_00144075;
extern unsigned char D_0014AEEC, D_0014B058;
extern int D_0014B05C;
extern float D_0015168C, D_00151690;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_016E50(int);
extern void func_081400(float, float);
extern void func_0814D8(float, float);
extern void func_081420(void);
extern void func_000B58(unsigned int);
extern void func_000F68(float);
extern void func_000BC8(void);
extern void func_090900(void);
extern int func_0F1C78(int);
extern unsigned char func_000BA8(int);
extern void func_000D10(void);
extern void func_023E80(Matrix *, Matrix *);
extern unsigned int func_000CB0(void);
extern void func_07CF68(Matrix *, float *, Matrix *, int);
extern void func_0171F8(int);
extern int func_023BC8(unsigned int);
extern int func_081230(int);
extern void func_077D68(int);
extern void func_0898E0(void);
extern void func_089748(int, float *);
extern void func_0AB078(void);
extern void func_0A4F70(void);
extern void func_0A6028(void);
extern void func_0B3C18(void);
extern void func_0A20F0(void);
extern void func_0AA0C0(void);
extern void func_0A0310(void);
extern void func_0A0BB8(void);
extern void func_0B0370(void);
extern void func_0ABCD0(void);
extern void func_0B4D18(void);
extern void func_0B5CA8(void);
extern void func_0B6260(void);
extern void func_0B65E8(void);
extern void func_09E320(void);
extern void func_09F0D0(void);
extern void func_0A3DB8(void);
extern void func_0A3F50(void);
extern void func_0A46E0(void);
extern void func_0A6818(void);
extern void func_0AA340(void);
extern void func_0A4C38(void);
extern void func_0A99C0(void);
extern void func_0AA498(void);
extern void func_0A41A8(void);
extern void func_0AC658(void);
extern void func_0AC9C0(void);
extern void func_0AD330(void);
extern void func_0AE960(void);
extern void func_0AF238(void);
extern void func_0B23C8(void);
extern void func_0A5218(void);
extern void func_0B6AF0(void);
extern void func_0A34C8(void);
extern void func_0A1138(void);
extern void func_09BB38(char *);
extern void func_090878(void);
extern void func_0908B0(void);
extern void func_089900(void);
extern void func_081A28(int, unsigned int);

void func_09C390(void)
{
    if (!D_00151685) {
        return;
    }
    if (D_0015170C) {
        goto restore_aspect;
    }

    func_016E50(1);
    func_081400(1.0f, 1.0f);
    func_0814D8(0.0f, 0.0f);
    func_081420();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000B58(0);
    func_000F68(D_0015168C);
    func_000BC8();

    if (D_00240270.mode == 31) {
        func_090900();
    } else {
        int menu = func_0F1C78(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_00144075 && func_000BA8(view)) {
                    func_000B58(view);
                    func_000D10();
                    func_023E80(&first, &second);
                    func_07CF68((Matrix *)func_000CB0(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_000BA8(view)) {
                    func_000B58(view);
                    func_000D10();
                    func_0171F8(view);
                }
            }
            func_090900();
        }
    }

    if (func_023BC8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_081230)(0);
        D_0014AEEC = 0;
        D_0014B058 = 0;
        func_077D68(D_0014B05C);
    }
    g_AspectRatioMult = 1.0f;
    func_000B58(0);
    func_000F68(D_00151690);
    func_000D10();
    func_0898E0();

    switch (D_00240270.mode) {
    case 1:
        func_0AB078();
        break;
    case 3:
        func_0A4F70();
        break;
    case 2:
        func_0A6028();
        break;
    case 4:
        func_0B3C18();
        break;
    case 5:
        func_0A20F0();
        break;
    case 6:
        func_089748(2, 0);
        func_0AA0C0();
        break;
    case 7:
        func_0A0310();
        break;
    case 8:
        func_0A0BB8();
        break;
    case 9:
    case 18:
        func_0B0370();
        break;
    case 10:
        func_0ABCD0();
        break;
    case 11:
        func_0B4D18();
        break;
    case 21:
        func_0B5CA8();
        break;
    case 22:
        func_0B6260();
        break;
    case 24:
        func_0B65E8();
        break;
    case 12:
        func_09E320();
        break;
    case 20:
        func_09F0D0();
        break;
    case 13:
        func_0A3DB8();
        break;
    case 26:
        func_0A3F50();
        break;
    case 27:
        func_0A46E0();
        break;
    case 56:
        func_0A6818();
        break;
    case 34:
        func_0AA340();
        break;
    case 35:
        func_0A4C38();
        break;
    case 38:
        func_0A99C0();
        break;
    case 37:
        func_0AA498();
        break;
    case 28:
        func_0A41A8();
        break;
    case 29:
        func_0AC658();
        break;
    case 30:
        func_0AC9C0();
        break;
    case 31:
        func_0AD330();
        break;
    case 32:
        func_0AE960();
        break;
    case 33:
        func_0AF238();
        break;
    case 14:
        func_0B23C8();
        break;
    case 15:
        func_0A5218();
        break;
    case 19:
        func_0B6AF0();
        break;
    case 16:
        func_0A34C8();
        break;
    case 17:
        func_0A1138();
        break;
    default:
        func_09BB38(0);
        break;
    }

    func_090878();
    if (func_023BC8(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_081230)(1);
        D_0014B058 = 0;
        func_077D68(D_0014B05C);
    }
    func_0908B0();
    func_089900();
    func_081A28(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
