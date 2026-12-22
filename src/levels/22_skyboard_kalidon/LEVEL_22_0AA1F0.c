/* RAC5 role
 * Symbol: func_0AA1F0
 * Name: UpdateMenuMode
 * Kind: inferred
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Runs the update of the current menu mode.
 * Evidence: It calls func_0AC188 (DrawSelectionGridMenu). Its case table has
 *   56 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0AA1F0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0AA1F0 */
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

extern Scene D_0027E5F0;
extern unsigned char D_0015BD85, D_0015BE0C, D_0014E78D;
extern unsigned char D_001555EC, D_00155758;
extern int D_0015575C;
extern float D_0015BD8C, D_0015BD90;
extern DisplayLists db_dlist;
extern float g_AspectRatioMult;

extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *, int, int);
extern void SetMirroring__Q34scee3Psp3Gumb(int);
extern void func_017280(int);
extern void func_08F118(float, float);
extern void func_08F1F0(float, float);
extern void func_08F138(void);
extern void func_000E08(unsigned int);
extern void func_001180(float);
extern void func_000E50(void);
extern void func_09E648(void);
extern int func_10A280(int);
extern unsigned char func_000E30(int);
extern void func_000F98(void);
extern void func_024C40(Matrix *, Matrix *);
extern unsigned int func_000F38(void);
extern void func_089C90(Matrix *, float *, Matrix *, int);
extern void func_017628(int);
extern int func_024988(unsigned int);
extern int func_08EF48(int);
extern void func_084C78(int);
extern void func_097628(void);
extern void func_097490(int, float *);
extern void func_0B8F78(void);
extern void func_0B2DD8(void);
extern void func_0B3E90(void);
extern void func_0C1B18(void);
extern void func_0AFF58(void);
extern void func_0B7F28(void);
extern void func_0AE178(void);
extern void func_0AEA20(void);
extern void func_0BE270(void);
extern void func_0B9BD0(void);
extern void func_0C2C18(void);
extern void func_0C3BA8(void);
extern void func_0C4160(void);
extern void func_0C44E8(void);
extern void func_0AC188(void);
extern void func_0ACF38(void);
extern void func_0B1C20(void);
extern void func_0B1DB8(void);
extern void func_0B2548(void);
extern void func_0B4680(void);
extern void func_0B81A8(void);
extern void func_0B2AA0(void);
extern void func_0B7828(void);
extern void func_0B8388(void);
extern void func_0B2010(void);
extern void func_0BA558(void);
extern void func_0BA8C0(void);
extern void func_0BB230(void);
extern void func_0BC860(void);
extern void func_0BD138(void);
extern void func_0C02C8(void);
extern void func_0B3080(void);
extern void func_0C49F0(void);
extern void func_0B1330(void);
extern void func_0AEFA0(void);
extern void func_0A9998(char *);
extern void func_09E5C0(void);
extern void func_09E5F8(void);
extern void func_097648(void);
extern void func_08F740(int, unsigned int);

void func_0AA1F0(void)
{
    if (!D_0015BD85) {
        return;
    }
    if (D_0015BE0C) {
        goto restore_aspect;
    }

    func_017280(1);
    func_08F118(1.0f, 1.0f);
    func_08F1F0(0.0f, 0.0f);
    func_08F138();
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(db_dlist.list, 0, 0);
    func_000E08(0);
    func_001180(D_0015BD8C);
    func_000E50();

    if (D_0027E5F0.mode == 31) {
        func_09E648();
    } else {
        int menu = func_10A280(0);

        if (menu != 11 && menu != 6 && menu != 12) {
            unsigned int view;
            Matrix first;
            Matrix second;

            for (view = 0; view < 2; ++view) {
                if (D_0014E78D && func_000E30(view)) {
                    func_000E08(view);
                    func_000F98();
                    func_024C40(&first, &second);
                    func_089C90((Matrix *)func_000F38(), first.f, &second, view);
                }
            }
            for (view = 0; view < 2; ++view) {
                if (func_000E30(view)) {
                    func_000E08(view);
                    func_000F98();
                    func_017628(view);
                }
            }
            func_09E648();
        }
    }

    if (func_024988(4)) {
        SetMirroring__Q34scee3Psp3Gumb(0);
        ((void (*)(int))func_08EF48)(0);
        D_001555EC = 0;
        D_00155758 = 0;
        func_084C78(D_0015575C);
    }
    g_AspectRatioMult = 1.0f;
    func_000E08(0);
    func_001180(D_0015BD90);
    func_000F98();
    func_097628();

    switch (D_0027E5F0.mode) {
    case 1:
        func_0B8F78();
        break;
    case 3:
        func_0B2DD8();
        break;
    case 2:
        func_0B3E90();
        break;
    case 4:
        func_0C1B18();
        break;
    case 5:
        func_0AFF58();
        break;
    case 6:
        func_097490(2, 0);
        func_0B7F28();
        break;
    case 7:
        func_0AE178();
        break;
    case 8:
        func_0AEA20();
        break;
    case 9:
    case 18:
        func_0BE270();
        break;
    case 10:
        func_0B9BD0();
        break;
    case 11:
        func_0C2C18();
        break;
    case 21:
        func_0C3BA8();
        break;
    case 22:
        func_0C4160();
        break;
    case 24:
        func_0C44E8();
        break;
    case 12:
        func_0AC188();
        break;
    case 20:
        func_0ACF38();
        break;
    case 13:
        func_0B1C20();
        break;
    case 26:
        func_0B1DB8();
        break;
    case 27:
        func_0B2548();
        break;
    case 56:
        func_0B4680();
        break;
    case 34:
        func_0B81A8();
        break;
    case 35:
        func_0B2AA0();
        break;
    case 38:
        func_0B7828();
        break;
    case 37:
        func_0B8388();
        break;
    case 28:
        func_0B2010();
        break;
    case 29:
        func_0BA558();
        break;
    case 30:
        func_0BA8C0();
        break;
    case 31:
        func_0BB230();
        break;
    case 32:
        func_0BC860();
        break;
    case 33:
        func_0BD138();
        break;
    case 14:
        func_0C02C8();
        break;
    case 15:
        func_0B3080();
        break;
    case 19:
        func_0C49F0();
        break;
    case 16:
        func_0B1330();
        break;
    case 17:
        func_0AEFA0();
        break;
    default:
        func_0A9998(0);
        break;
    }

    func_09E5C0();
    if (func_024988(4)) {
        SetMirroring__Q34scee3Psp3Gumb(1);
        ((void (*)(int))func_08EF48)(1);
        D_00155758 = 0;
        func_084C78(D_0015575C);
    }
    func_09E5F8();
    func_097648();
    func_08F740(0, 0xFFFFFFFFU);

restore_aspect:
    g_AspectRatioMult = 0.95f;
}
